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


    void RenderGraphPass::ReadStandardTexture(ResourceID resourceID)
    {
        m_StandardTextureReads.push_back(resourceID);
        m_AllResourceAccesses.push_back(resourceID);
    }


    void RenderGraphPass::WriteStandardTexture(ResourceID resourceID)
    {
        m_StandardTextureWrites.push_back(resourceID);
        m_AllResourceAccesses.push_back(resourceID);
    }


    void RenderGraphPass::ReadStorageTexture(ResourceID resourceID)
    {
        m_StorageTextureReads.push_back(resourceID);
        m_AllResourceAccesses.push_back(resourceID);
    }


    void RenderGraphPass::WriteStorageTexture(ResourceID resourceID)
    {
        m_StorageTextureWrites.push_back(resourceID);
        m_AllResourceAccesses.push_back(resourceID);
    }


    void RenderGraphPass::ReadStorageBuffer(ResourceID resourceID)
    {
        m_StorageBufferReads.push_back(resourceID);
        m_AllResourceAccesses.push_back(resourceID);
    }


    void RenderGraphPass::WriteStorageBuffer(ResourceID resourceID)
    {
        m_StorageBufferWrites.push_back(resourceID);
        m_AllResourceAccesses.push_back(resourceID);
    }


    void RenderGraphPass::ReadUniformBuffer(ResourceID resourceID)
    {
        m_UniformBufferReads.push_back(resourceID);
        m_AllResourceAccesses.push_back(resourceID);
    }


    void RenderGraphPass::WriteUniformBuffer(ResourceID resourceID)
    {
        m_UniformBufferWrites.push_back(resourceID);
        m_AllResourceAccesses.push_back(resourceID);
    }


    const std::vector<RenderPassID>& RenderGraphPass::GetExplicitDependencies() const
    {
        return m_ExplicitDependencies;
    }


    Vec3 RenderGraphPass::GetWriteAttachmentDimensions() const
    {
        return m_WriteAttachmentDimensions;
    }


    const std::string_view& RenderGraphPass::GetName() const
    {
        return m_Name;
    }


    void RenderGraphPass::AddDependency(RenderPassID renderPass)
    {
        m_ExplicitDependencies.push_back(renderPass);
    }


    const std::vector<ResourceID>& RenderGraphPass::GetResourceAccesses() const
    {
        return m_AllResourceAccesses;
    }


    const std::vector<ResourceID>& RenderGraphPass::GetStandardTextureReads() const
    {
        return m_StandardTextureReads;
    }


    const std::vector<ResourceID>& RenderGraphPass::GetStandardTextureWrites() const
    {
        return m_StandardTextureWrites;
    }


    const std::vector<ResourceID>& RenderGraphPass::GetStorageTextureReads() const
    {
        return m_StorageTextureReads;
    }


    const std::vector<ResourceID>& RenderGraphPass::GetStorageTextureWrites() const
    {
        return m_StorageTextureWrites;
    }


    const std::vector<ResourceID>& RenderGraphPass::GetStorageBufferReads() const
    {
        return m_StorageBufferReads;
    }


    const std::vector<ResourceID>& RenderGraphPass::GetStorageBufferWrites() const
    {
        return m_StorageBufferWrites;
    }


    const std::vector<ResourceID>& RenderGraphPass::GetUniformBufferReads() const
    {
        return m_UniformBufferReads;
    }


    const std::vector<ResourceID>& RenderGraphPass::GetUniformBufferWrites() const
    {
        return m_UniformBufferWrites;
    }


    bool RenderGraphPass::operator==(const RenderGraphPass& other) const noexcept
    {
        return m_AllResourceAccesses == other.m_AllResourceAccesses &&
                m_StandardTextureReads == other.m_StandardTextureReads &&
                m_StandardTextureWrites == other.m_StandardTextureWrites &&
                m_StorageTextureReads == other.m_StorageTextureReads &&
                m_StorageTextureWrites == other.m_StorageTextureWrites &&
                m_StorageBufferReads == other.m_StorageBufferReads &&
                m_StorageBufferWrites == other.m_StorageBufferWrites &&
                m_UniformBufferReads == other.m_UniformBufferReads &&
                m_UniformBufferWrites == other.m_UniformBufferWrites;
    }

}
