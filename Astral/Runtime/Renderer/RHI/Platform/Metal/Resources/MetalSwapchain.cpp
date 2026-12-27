/**
* @file MetalSwapchain.cpp
* @author Andrew Fagan
* @date 3/23/26
*/

#include "MetalSwapchain.h"

#include "MetalRenderTarget.h"
#include "Core/Utilities/Asserts.h"
#include "Renderer/RHI/RendererAPI.h"
#include "Renderer/RHI/Platform/Metal/Common/MTLEnumConversions.h"

namespace Astral {

    MetalSwapchain::MetalSwapchain(const MetalSwapchainDesc& metalSwapchainDesc) :
        m_Device(metalSwapchainDesc.Device),
        m_CAMetalLayer(metalSwapchainDesc.CAMetalLayer),
        m_SharedEvents()
    {
        ASSERT(m_CAMetalLayer, "Metal Swapchain can not be created with null CA::MetalLayer")
        UVec2 windowExtent = RendererAPI::GetContext().GetWindowFramebufferDimensions();
        m_CAMetalLayer->setDrawableSize(CGSizeMake(windowExtent.x, windowExtent.y));
        m_CAMetalLayer->setMaximumDrawableCount(3);

        CreateSharedEvents();
    }


    MetalSwapchain::~MetalSwapchain()
    {
        DestroySharedEvents();
    }


    GraphicsRef<RenderTarget> MetalSwapchain::AcquireNextImage()
    {
        PROFILE_SCOPE("MetalSwapchain::AcquireNextImage")

        uint32 numSwapchainImages = GetNumberOfImages();

        uint64 currentFrameNumber = SceneRenderer::GetFrameNumber() + 1; // Add one to make the frame number 1-based instead of 0-based
        if (currentFrameNumber > 3)
        {
            m_SharedEvents[m_NextSharedEventIndex]->waitUntilSignaledValue(currentFrameNumber - numSwapchainImages, 1'000'000'000); // 1 million seconds (basically no timeout)
        }

        CA::MetalDrawable* nextDrawable = m_CAMetalLayer->nextDrawable();
        

        MetalRenderTargetDesc renderTargetDesc = {
            .Device = m_Device,
            .Drawable = nextDrawable,
            .RenderCompleteSharedEvent = m_SharedEvents[m_NextSharedEventIndex]
        };


        m_NextSharedEventIndex++;
        if (m_NextSharedEventIndex == numSwapchainImages) { m_NextSharedEventIndex = 0; }

         return CreateGraphicsRef<MetalRenderTarget>(renderTargetDesc);
    }


    uint32 MetalSwapchain::GetNumberOfImages()
    {
        return m_CAMetalLayer->maximumDrawableCount();
    }


    ImageFormat MetalSwapchain::GetImageFormat()
    {
        MTL::PixelFormat swapchainImageFormat = m_CAMetalLayer->pixelFormat();
        return ConvertMTLPixelFormatToImageFormat(swapchainImageFormat);
    }


    UVec2 MetalSwapchain::GetImageDimensions()
    {
        CGSize dimensions = m_CAMetalLayer->drawableSize();
        return UVec2(dimensions.width, dimensions.height);
    }


    void MetalSwapchain::RecreateSwapchain(uint32 width, uint32 height)
    {
        m_CAMetalLayer->setDrawableSize(CGSizeMake(width, height));
    }


    void MetalSwapchain::RecreateSwapchain(bool isVSyncEnabled)
    {
        m_CAMetalLayer->setDisplaySyncEnabled(isVSyncEnabled);
    }


    void* MetalSwapchain::GetNativeHandle()
    {
        return m_CAMetalLayer;
    }


    void MetalSwapchain::CreateSharedEvents()
    {
        for (int i = 0; i < GetNumberOfImages(); i++)
        {
            MTL::SharedEvent* sharedEvent = m_Device->newSharedEvent();
            m_SharedEvents.push_back(sharedEvent);
        }
    }


    void MetalSwapchain::DestroySharedEvents()
    {
        for (int i = 0; i < GetNumberOfImages(); i++)
        {
            m_SharedEvents[i]->release();
        }
        m_SharedEvents.clear();
    }

}

