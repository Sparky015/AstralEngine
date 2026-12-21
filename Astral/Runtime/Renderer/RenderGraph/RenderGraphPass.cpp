/**
* @file RenderGraphPass.cpp
* @author Andrew Fagan
* @date 7/7/2025
*/

#include "RenderGraphPass.h"

namespace Astral {

    RenderGraphPass::RenderGraphPass(Vec3 resourceDimensions, const std::string_view& name, const std::function<void(RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext)>& callback) :
        m_WriteAttachmentDimensions(resourceDimensions),
        m_Name(name),
        m_Callback(callback)
    {}

    bool RenderGraphPass::ExternalResource::operator==(const ExternalResource& other) const noexcept
    {
        return OwningPass == other.OwningPass && Name == other.Name && OptimalImageLayout == other.OptimalImageLayout;
    }


    void RenderGraphPass::ReadStandardTexture(RenderGraphPass* owningSubpass, const std::string_view& name, ImageLayout optimalImageLayout)
    {
        ExternalResource externalAttachment = {
            .OwningPass = owningSubpass,
            .Name = name,
            .OptimalImageLayout = optimalImageLayout,
        };

        m_StandardTextureReadAttachments.push_back(externalAttachment);
    }


    void RenderGraphPass::WriteStandardTexture(RenderGraphPass* owningSubpass, const std::string_view& name, ImageLayout optimalImageLayout)
    {
        ExternalResource externalAttachment = {
            .OwningPass = owningSubpass,
            .Name = name,
            .OptimalImageLayout = optimalImageLayout,
        };

        m_StandardTextureWriteAttachments.push_back(externalAttachment);
    }


    void RenderGraphPass::ReadStorageTexture(RenderGraphPass* owningSubpass, const std::string_view& name)
    {
        ExternalResource externalAttachment = {
            .OwningPass = owningSubpass,
            .Name = name,
        };

        m_ExternalStorageTextureReads.push_back(externalAttachment);
    }


    void RenderGraphPass::WriteStorageTexture(RenderGraphPass* owningSubpass, const std::string_view& name)
    {
        ExternalResource externalAttachment = {
            .OwningPass = owningSubpass,
            .Name = name,
        };

        m_ExternalStorageTextureWrites.push_back(externalAttachment);
    }


    void RenderGraphPass::ReadStorageBuffer(RenderGraphPass* owningSubpass, const std::string_view& name)
    {
        ExternalResource externalAttachment = {
            .OwningPass = owningSubpass,
            .Name = name,
        };

        m_ExternalStorageBufferReads.push_back(externalAttachment);
    }


    void RenderGraphPass::WriteStorageBuffer(RenderGraphPass* owningSubpass, const std::string_view& name)
    {
        ExternalResource externalAttachment = {
            .OwningPass = owningSubpass,
            .Name = name,
        };

        m_ExternalStorageBufferWrites.push_back(externalAttachment);
    }


    void RenderGraphPass::ReadUniformBuffer(RenderGraphPass* owningSubpass, const std::string_view& name)
    {
        ExternalResource externalAttachment = {
            .OwningPass = owningSubpass,
            .Name = name,
        };

        m_ExternalUniformBufferReads.push_back(externalAttachment);
    }


    void RenderGraphPass::WriteUniformBuffer(RenderGraphPass* owningSubpass, const std::string_view& name)
    {
        ExternalResource externalAttachment = {
            .OwningPass = owningSubpass,
            .Name = name,
        };

        m_ExternalUniformBufferWrites.push_back(externalAttachment);
    }


    void RenderGraphPass::CreateColorAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout)
    {
        LocalAttachment localAttachment = {
            .AttachmentDescription = attachmentDescription,
            .Name = name,
            .OptimalImageLayout = optimalImageLayout,
            .InitialLayout = attachmentDescription.InitialLayout,
            .AttachmentType = AttachmentType::COLOR,
            .LastKnownLayout = attachmentDescription.InitialLayout
        };

        m_LocalAttachments.push_back(localAttachment);

        AttachmentIndex attachmentIndex = m_LocalAttachments.size() - 1;
        m_ColorAttachments.push_back(attachmentIndex);
    }


    void RenderGraphPass::CreateResolveAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout)
    {
        LocalAttachment localAttachment = {
            .AttachmentDescription = attachmentDescription,
            .Name = name,
            .OptimalImageLayout = optimalImageLayout,
            .InitialLayout = attachmentDescription.InitialLayout,
            .AttachmentType = AttachmentType::RESOLVE,
            .LastKnownLayout = attachmentDescription.InitialLayout
        };

        m_LocalAttachments.push_back(localAttachment);

        AttachmentIndex attachmentIndex = m_LocalAttachments.size() - 1;
        m_ResolveAttachments.push_back(attachmentIndex);
    }


    void RenderGraphPass::CreateDepthStencilAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout)
    {
        LocalAttachment localAttachment = {
            .AttachmentDescription = attachmentDescription,
            .Name = name,
            .OptimalImageLayout = optimalImageLayout,
            .InitialLayout = attachmentDescription.InitialLayout,
            .AttachmentType = AttachmentType::DEPTH_STENCIL,
            .LastKnownLayout = attachmentDescription.InitialLayout
        };

        m_LocalAttachments.push_back(localAttachment);

        AttachmentIndex attachmentIndex = m_LocalAttachments.size() - 1;
        m_DepthStencilAttachment = attachmentIndex;
    }


    void RenderGraphPass::CreateStorageImage(const RenderPassStorageImageDescription& storageImageDescription, const std::string_view& name)
    {
        m_StorageImages.push_back(storageImageDescription);
        m_StorageImages.back().Name = name;
    }


    void RenderGraphPass::CreateStorageBuffer(uint32 size, GPUMemoryType memoryType, const std::string_view& name)
    {
        RenderPassBufferDescription storageBufferDescription = {
            .Length = size,
            .MemoryType = memoryType,
            .Name = name,
            .BufferType = RenderGraphBufferType::STORAGE
        };

        m_Buffers.push_back(storageBufferDescription);
    }


    void RenderGraphPass::CreateUniformBuffer(uint32 size, GPUMemoryType memoryType, const std::string_view& name)
    {
        RenderPassBufferDescription uniformBufferDescription = {
            .Length = size,
            .MemoryType = memoryType,
            .Name = name,
            .BufferType = RenderGraphBufferType::UNIFORM
        };

        m_Buffers.push_back(uniformBufferDescription);
    }


    const std::vector<RenderGraphPass::RenderPassStorageImageDescription>& RenderGraphPass::GetLocalStorageTextures() const
    {
        return m_StorageImages;
    }


    const std::vector<RenderGraphPass::RenderPassBufferDescription>& RenderGraphPass::GetLocalBuffers() const
    {
        return m_Buffers;
    }


    AttachmentIndex RenderGraphPass::GetLocalResource(const std::string_view& name) const
    {
        for (int i = 0; i < m_LocalAttachments.size(); i++)
        {
            if (m_LocalAttachments[i].Name == name) { return i; }
        }

        for (int i = 0; i < m_StorageImages.size(); i++)
        {
            if (m_StorageImages[i].Name == name) { return i; }
        }

        for (int i = 0; i < m_StorageImages.size(); i++)
        {
            if (m_Buffers[i].Name == name) { return i; }
        }

        return NullAttachmentIndex;
    }


    void RenderGraphPass::AddDependency(RenderGraphPass* renderPass)
    {
        m_ExplicitDependencies.push_back(renderPass);
    }


    bool RenderGraphPass::operator==(const RenderGraphPass& other) const noexcept
    {
        return m_LocalAttachments == other.m_LocalAttachments &&
                m_StandardTextureReadAttachments == other.m_StandardTextureReadAttachments &&
                m_ColorAttachments == other.m_ColorAttachments &&
                m_ResolveAttachments == other.m_ResolveAttachments &&
                m_DepthStencilAttachment == other.m_DepthStencilAttachment;
    }

}
