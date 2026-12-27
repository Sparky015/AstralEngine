/**
* @file VulkanSwapchain.cpp
* @author Andrew Fagan
* @date 5/13/25
*/

#include "VulkanSwapchain.h"

#include "VulkanRenderTarget.h"
#include "Profiler/Instrumentation/ScopeProfiler.h"
#include "Core/Utilities/Asserts.h"
#include "Core/Utilities/Loggers.h"
#include "Renderer/RHI/Platform/Vulkan/Common/VkEnumConversions.h"

namespace Astral {

    VulkanSwapchain::VulkanSwapchain(const VulkanSwapchainDesc& vulkanSwapchainDesc) :
        m_Device(vulkanSwapchainDesc.Device),
        m_SelectedPhysicalDevice(vulkanSwapchainDesc.PhysicalDevice),
        m_WindowSurface(vulkanSwapchainDesc.WindowSurface),
        m_QueueFamilyIndex(vulkanSwapchainDesc.QueueFamilyIndex),
        m_NumberOfSwapchainImages(vulkanSwapchainDesc.NumberOfSwapchainImages),
        m_Swapchain(VK_NULL_HANDLE),
        m_SwapchainImageFormat(ImageFormat::UNDEFINED),
        m_Images(),
        m_ImageViews(),
        m_RenderCompleteSemaphores(),
        m_ImageAvailableSemaphores(),
        m_Fences(),
        m_CurrentSemaphorePairIndex(0)
    {
        VkExtent2D extent = m_SelectedPhysicalDevice.surfaceCapabilities.currentExtent;
        CreateSwapchain(extent.width, extent.height);
        CreateSemaphores();
        CreateFences();
        CreateRenderTargets();
    }


    VulkanSwapchain::~VulkanSwapchain()
    {
        DestroyRenderTargets();
        DestroyFences();
        DestroySemaphores();
        DestroySwapchain();
    }


    GraphicsRef<RenderTarget> VulkanSwapchain::AcquireNextImage()
    {
        PROFILE_SCOPE("VulkanSwapchain::AcquireNextImage")

        VkResult result = vkWaitForFences(m_Device, 1, &m_Fences[m_CurrentSemaphorePairIndex], VK_TRUE, UINT64_MAX);
        ASSERT(result == VK_SUCCESS, "Failed to wait on fence!");

        result = vkResetFences(m_Device, 1, &m_Fences[m_CurrentSemaphorePairIndex]);
        ASSERT(result == VK_SUCCESS, "Failed to reset fence!");


        uint32 imageIndex;
        result = vkAcquireNextImageKHR(m_Device, m_Swapchain, UINT64_MAX, m_ImageAvailableSemaphores[m_CurrentSemaphorePairIndex], VK_NULL_HANDLE, &imageIndex);
        ASSERT(result == VK_SUCCESS || result == VK_SUBOPTIMAL_KHR || result == VK_ERROR_OUT_OF_DATE_KHR, "Failed to acquire swapchain image!");

        if (result == VK_SUBOPTIMAL_KHR || result == VK_ERROR_OUT_OF_DATE_KHR) { return nullptr; }


        // For RenderCompleteSemaphore, the presentation engine needs to be done with the semaphore to use it again, which is only guaranteed after you manage to reacquire the matching swapchain image.
        // The fence and image available semaphore are both only managed and used within the application itself.
        m_RenderTargets[imageIndex]->SetSyncPrimatives(m_RenderCompleteSemaphores[imageIndex], m_ImageAvailableSemaphores[m_CurrentSemaphorePairIndex], m_Fences[m_CurrentSemaphorePairIndex]);

        m_CurrentSemaphorePairIndex++;
        if (m_CurrentSemaphorePairIndex == 3) { m_CurrentSemaphorePairIndex = 0; }

        return m_RenderTargets[imageIndex];
    }


    ImageFormat VulkanSwapchain::GetImageFormat()
    {
        return m_SwapchainImageFormat;
    }


    UVec2 VulkanSwapchain::GetImageDimensions()
    {
        return m_ImageDimensions;
    }


    uint32 VulkanSwapchain::ChooseNumSwapchainImages(const VkSurfaceCapabilitiesKHR& capabilities)
    {
        uint32 requestedNumberOfImage = (m_NumberOfSwapchainImages < capabilities.minImageCount) ? capabilities.minImageCount : m_NumberOfSwapchainImages;
        uint32 finalNumberOfImages = 0;

        if (capabilities.maxImageCount > 0 && requestedNumberOfImage > capabilities.maxImageCount)
            { finalNumberOfImages = capabilities.maxImageCount; }
        else
            { finalNumberOfImages = requestedNumberOfImage; }

        return finalNumberOfImages;
    }


    VkPresentModeKHR VulkanSwapchain::ChoosePresentMode(const std::vector<VkPresentModeKHR>& presentModes)
    {
        VkPresentModeKHR primaryMode;
        VkPresentModeKHR backupMode;

        if (m_IsVSyncEnabled)
        {
            primaryMode = VK_PRESENT_MODE_FIFO_RELAXED_KHR;
            backupMode = VK_PRESENT_MODE_FIFO_KHR;
        }
        else
        {
            primaryMode = VK_PRESENT_MODE_MAILBOX_KHR;
            backupMode = VK_PRESENT_MODE_IMMEDIATE_KHR;
        }

        bool isBackupPresent = false;

        for (const VkPresentModeKHR& mode : presentModes)
        {
            if (mode == primaryMode)
            {
                return mode;
            }
            else if (mode == backupMode)
            {
                isBackupPresent = true;
            }
        }

        if (isBackupPresent)
        {
            return backupMode;
        }


        return VK_PRESENT_MODE_FIFO_KHR; // Always supported
    }


    VkSurfaceFormatKHR VulkanSwapchain::ChooseSurfaceFormatAndColorSpace(const std::vector<VkSurfaceFormatKHR>& availableFormats)
    {
        for (const VkSurfaceFormatKHR& availableFormat : availableFormats)
        {
            if (availableFormat.format == VK_FORMAT_B8G8R8A8_UNORM &&
                availableFormat.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
                {
                    m_SwapchainImageFormat = ConvertVkFormatToImageFormat(availableFormat.format);
                    return availableFormat;
                }
        }

        AE_WARN("Swapchain format and color space defaulted to the first choice! Preferred format or color space is not available!");
        m_SwapchainImageFormat = ConvertVkFormatToImageFormat(availableFormats[0].format);
        return availableFormats[0];
    }


    VkImageView VulkanSwapchain::CreateImageView(VkDevice device, VkImage image, VkFormat format, VkImageAspectFlags aspectFlags,
                                VkImageViewType viewType, uint32 layerCount, uint32 mipLevels)
    {
        VkImageViewCreateInfo viewInfo = {
            .sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO,
            .pNext = nullptr,
            .flags = 0,
            .image = image,
            .viewType = viewType,
            .format = format,
            .components = {
                .r = VK_COMPONENT_SWIZZLE_IDENTITY,
                .g = VK_COMPONENT_SWIZZLE_IDENTITY,
                .b = VK_COMPONENT_SWIZZLE_IDENTITY,
                .a = VK_COMPONENT_SWIZZLE_IDENTITY
            },
            .subresourceRange = {
                .aspectMask = aspectFlags,
                .baseMipLevel = 0,
                .levelCount = mipLevels,
                .baseArrayLayer = 0,
                .layerCount = 1,
            }
        };

        VkImageView imageView;
        VkResult result = vkCreateImageView(device, &viewInfo, nullptr, &imageView);
        ASSERT(result == VK_SUCCESS, "Vulkan failed to create image view!");
        return imageView;
    }


    void VulkanSwapchain::CreateSwapchain(uint32 imageWidth, uint32 imageHeight)
    {
        m_ImageDimensions = UVec2(imageWidth, imageHeight);

        VkSurfaceCapabilitiesKHR surfaceCapabilities;
        vkGetPhysicalDeviceSurfaceCapabilitiesKHR(m_SelectedPhysicalDevice.physicalDevice, m_WindowSurface, &surfaceCapabilities);

        m_NumberOfSwapchainImages = ChooseNumSwapchainImages(surfaceCapabilities);


        const std::vector<VkPresentModeKHR>& presentModes = m_SelectedPhysicalDevice.presentModes;

        VkPresentModeKHR presentMode = ChoosePresentMode(presentModes);
        VkSurfaceFormatKHR surfaceFormat = ChooseSurfaceFormatAndColorSpace(m_SelectedPhysicalDevice.surfaceFormats);

        VkSwapchainCreateInfoKHR swapChainCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
            .pNext = nullptr,
            .flags = 0,
            .surface = m_WindowSurface,
            .minImageCount = m_NumberOfSwapchainImages,
            .imageFormat = surfaceFormat.format,
            .imageColorSpace = surfaceFormat.colorSpace,
            .imageExtent = {imageWidth, imageHeight},
            .imageArrayLayers = 1,
            .imageUsage = (VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT | VK_IMAGE_USAGE_TRANSFER_DST_BIT),
            .imageSharingMode = VK_SHARING_MODE_EXCLUSIVE,
            .queueFamilyIndexCount = 1,
            .pQueueFamilyIndices = &m_QueueFamilyIndex,
            .preTransform = surfaceCapabilities.currentTransform,
            .compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR,
            .presentMode = presentMode,
            .clipped = VK_TRUE,
            .oldSwapchain = m_Swapchain
        };

        VkResult result = vkCreateSwapchainKHR(m_Device, &swapChainCreateInfo, nullptr, &m_Swapchain);
        ASSERT(result == VK_SUCCESS, "Vulkan swapchain failed to create!");


        // Destroys the old swapchain and its image views
        if (swapChainCreateInfo.oldSwapchain)
        {
            for (const VkImageView& imageView : m_ImageViews)
            {
                vkDestroyImageView(m_Device, imageView, nullptr);
            }

            vkDestroySwapchainKHR(m_Device, swapChainCreateInfo.oldSwapchain, nullptr);

            m_Images.clear();
            m_ImageViews.clear();
        }



        uint32 numberOfSwapchainImages = 0;
        result = vkGetSwapchainImagesKHR(m_Device, m_Swapchain, &numberOfSwapchainImages, nullptr);
        ASSERT(result == VK_SUCCESS, "Vulkan swapchain failed to get number of images!");

        m_Images.resize(numberOfSwapchainImages);
        m_ImageViews.resize(numberOfSwapchainImages);

        result = vkGetSwapchainImagesKHR(m_Device, m_Swapchain, &numberOfSwapchainImages, m_Images.data());
        ASSERT(result == VK_SUCCESS, "Vulkan swapchain failed to get images!");

        int32 layerCount = 1;
        int mipLevels = 1;

        for (uint32 i = 0; i < numberOfSwapchainImages; i++)
        {
            m_ImageViews[i] = CreateImageView(m_Device, m_Images[i], surfaceFormat.format,
                            VK_IMAGE_ASPECT_COLOR_BIT, VK_IMAGE_VIEW_TYPE_2D, layerCount, mipLevels);
        }

    }


    void VulkanSwapchain::DestroySwapchain()
    {
        for (const VkImageView& imageView : m_ImageViews)
        {
            vkDestroyImageView(m_Device, imageView, nullptr);
        }

        vkDestroySwapchainKHR(m_Device, m_Swapchain, nullptr);

        m_Images.clear();
        m_ImageViews.clear();
    }


    void VulkanSwapchain::CreateSemaphores()
    {
        VkSemaphoreCreateInfo semaphoreCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO,
            .pNext = nullptr,
            .flags = VK_SEMAPHORE_TYPE_BINARY,
        };

        m_ImageAvailableSemaphores.resize(m_NumberOfSwapchainImages);
        m_RenderCompleteSemaphores.resize(m_NumberOfSwapchainImages);

        for (int i = 0; i < m_NumberOfSwapchainImages; i++)
        {
            VkResult result = vkCreateSemaphore(m_Device, &semaphoreCreateInfo, nullptr, &m_RenderCompleteSemaphores[i]);
            ASSERT(result == VK_SUCCESS, "Semaphore failed to create!");
            result = vkCreateSemaphore(m_Device, &semaphoreCreateInfo, nullptr, &m_ImageAvailableSemaphores[i]);
            ASSERT(result == VK_SUCCESS, "Semaphore failed to create!");
        }
    }


    void VulkanSwapchain::DestroySemaphores()
    {
        for (int i = 0; i < m_ImageAvailableSemaphores.size(); i++)
        {
            vkDestroySemaphore(m_Device, m_ImageAvailableSemaphores[i], nullptr);
            vkDestroySemaphore(m_Device, m_RenderCompleteSemaphores[i], nullptr);
        }

        m_ImageAvailableSemaphores.clear();
        m_RenderCompleteSemaphores.clear();
    }


    void VulkanSwapchain::CreateFences()
    {
        VkFenceCreateInfo fenceCreateInfo = {
            .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO,
            .pNext = nullptr,
            .flags = VK_FENCE_CREATE_SIGNALED_BIT
        };

        m_Fences.resize(m_NumberOfSwapchainImages);

        for (int i = 0; i < m_NumberOfSwapchainImages; i++)
        {
            VkResult result = vkCreateFence(m_Device, &fenceCreateInfo, nullptr, &m_Fences[i]);
            ASSERT(result == VK_SUCCESS, "Fence failed to create!");
        }
    }


    void VulkanSwapchain::DestroyFences()
    {
        for (int i = 0; i < m_NumberOfSwapchainImages; i++)
        {
            vkDestroyFence(m_Device, m_Fences[i], nullptr);
        }
        m_Fences.clear();
    }


    void VulkanSwapchain::CreateRenderTargets()
    {
        m_RenderTargets.clear();

        for (uint32 i = 0; i < m_NumberOfSwapchainImages; i++)
        {
            VulkanRenderTargetDesc renderTargetDesc = {
                .Device = m_Device,
                .Image = m_Images[i],
                .ImageView = m_ImageViews[i],
                .Format = m_SwapchainImageFormat,
                .Layout = ImageLayout::UNDEFINED,
                .ImageIndex = i,
                .ImageAvailableSemaphore = m_ImageAvailableSemaphores[i],
                .RenderCompleteSemaphore = m_RenderCompleteSemaphores[i],
                .ImageWidth = m_ImageDimensions.x,
                .ImageHeight = m_ImageDimensions.y
            };

            m_RenderTargets.emplace_back(CreateGraphicsRef<VulkanRenderTarget>(renderTargetDesc));
        }
    }


    void VulkanSwapchain::DestroyRenderTargets()
    {
        m_RenderTargets.clear();
    }


    void VulkanSwapchain::RecreateSwapchain(uint32 width, uint32 height)
    {
        m_RenderTargets.clear();
        DestroyFences();
        DestroySemaphores();

        CreateSwapchain(width, height);
        CreateSemaphores();
        CreateFences();
        CreateRenderTargets();

        m_CurrentSemaphorePairIndex = 0;
    }


    void VulkanSwapchain::RecreateSwapchain(bool isVSyncEnabled)
    {
        m_IsVSyncEnabled = isVSyncEnabled;

        m_RenderTargets.clear();
        DestroyFences();
        DestroySemaphores();

        CreateSwapchain(m_ImageDimensions.x, m_ImageDimensions.y);
        CreateSemaphores();
        CreateFences();
        CreateRenderTargets();

        m_CurrentSemaphorePairIndex = 0;
    }

}
