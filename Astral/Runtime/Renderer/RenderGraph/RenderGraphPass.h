/**
* @file RenderGraphPass.h
* @author Andrew Fagan
* @date 7/7/2025
*/

#pragma once

#include "Renderer/Common/SceneRendererTypes.h"
#include "Renderer/RHI/Resources/Renderpass.h"

#include <functional>

namespace Astral {

    // Used to reference the dimensions of the output texture/render target of the render graph
    static constexpr Vec3 RenderGraph_OutputAttachmentDimensions = Vec3(-1);

    // Used to reference the dimensions of the window framebuffer
    static constexpr Vec3 RenderGraph_WindowFramebufferDimensions = Vec3(-2);

    // Used to reference the dimensions of the rendering viewport
    static constexpr Vec3 RenderGraph_ViewportDimensions = Vec3(-3);

    using ResourceID = uint32;
    static constexpr ResourceID NullResourceID = -1;

    using RenderPassID = uint8;
    static constexpr RenderPassID NullRenderPassID = -1;


    enum class AttachmentType
    {
        COLOR,
        DEPTH_STENCIL,
        RESOLVE
    };

    enum class RenderGraphBufferType
    {
        STORAGE,
        UNIFORM
    };

    /**
     * @brief Contains information needed by render passes when they are being executed
     */
    struct RenderGraphPassExecutionContext
    {
        CommandBufferHandle CommandBuffer;
        RenderPassHandle RenderPass;
        DescriptorSetHandle ReadAttachments;
        UVec2 ViewportSize;
    };

    /**
     * @brief Defines a render pass that can be added to a render graph
     * @warning Each instance should only be used with one render graph at a time
     */
    class RenderGraphPass
    {
    public:

        /**
         * @brief Constructor for RenderGraphPass
         * @param resourceDimensions The resource dimensions for the textures being used as write attachments in the render pass. X and Y are dimensions in the textures, and Z is the number of layers in the textures
         * @param name The name for the render graph pass (should be unique in render graph)
         * @param callback Callback that will actually execute on the render pass and make the API calls
         */
        explicit RenderGraphPass(Vec3 resourceDimensions, const std::string_view& name, const std::function<void(RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext)>& callback);

        /**
         * @brief Links an attachment from another render pass to use as read input in this render pass
         * @param resourceID The ID of the resource to read
         */
        void ReadStandardTexture(ResourceID resourceID);

        /**
         * @brief Links an attachment from another render pass to use as input in this render pass
         * @param resourceID The ID of the resource to write
         */
        void WriteStandardTexture(ResourceID resourceID);

        /**
         * @brief Links an storage texture from another render pass to use as input in this render pass
         * @param resourceID The ID of the resource to read
         */
        void ReadStorageTexture(ResourceID resourceID);

        /**
         * @brief Links an storage texture from another render pass to use as input in this render pass
         * @param resourceID The ID of the resource to write
         */
        void WriteStorageTexture(ResourceID resourceID);

        /**
         * @brief Links an storage buffer from another render pass to use as input in this render pass
         * @param resourceID The ID of the resource to read
         */
        void ReadStorageBuffer(ResourceID resourceID);

        /**
         * @brief Links an storage buffer from another render pass to use as input in this render pass
         * @param resourceID The ID of the resource to write
         */
        void WriteStorageBuffer(ResourceID resourceID);

        /**
         * @brief Links an storage texture from another render pass to use as input in this render pass
         * @param resourceID The ID of the resource to read
         */
        void ReadUniformBuffer(ResourceID resourceID);

        /**
         * @brief Links an uniform buffer from another render pass to use as input in this render pass
         * @param resourceID The ID of the resource to write
         */
        void WriteUniformBuffer(ResourceID resourceID);

        /**
         * @brief Adds a dependency to this render pass
         * @param renderPass The render pass that the instance is dependent on
         */
        void AddDependency(RenderPassID renderPass);

        /**
         * @brief Gets the resource IDs accessed by this render pass
         * @return The resource IDs accessed by this render pass
         */
        const std::vector<ResourceID>& GetResourceAccesses() const;

        /**
         * @brief Gets the read input attachments that were linked to this render pass
         * @return The read input attachments linked to this render pass
         */
        const std::vector<ResourceID>& GetStandardTextureReads() const;

        /**
         * @brief Gets the write input attachments that were linked to this render pass
         * @return The write input attachments linked to this render pass
         */
        const std::vector<ResourceID>& GetStandardTextureWrites() const;


        /**
         * @brief Gets the read storage textures that were linked to this render pass
         * @return The read storage textures linked to this render pass
         */
        const std::vector<ResourceID>& GetStorageTextureReads() const;


        /**
         * @brief Gets the write storage textures that were linked to this render pass
         * @return The write storage textures linked to this render pass
         */
        const std::vector<ResourceID>& GetStorageTextureWrites() const;


        /**
         * @brief Gets the read storage buffers that were linked to this render pass
         * @return The read storage buffers linked to this render pass
         */
        const std::vector<ResourceID>& GetStorageBufferReads() const;


        /**
         * @brief Gets the write storage buffers that were linked to this render pass
         * @return The write storage buffers linked to this render pass
         */
        const std::vector<ResourceID>& GetStorageBufferWrites() const;

        /**
         * @brief Gets the read uniform buffers that were linked to this render pass
         * @return The read uniform buffers linked to this render pass
         */
        const std::vector<ResourceID>& GetUniformBufferReads() const;

        /**
         * @brief Gets the write uniform buffers that were linked to this render pass
         * @return The write uniform buffers linked to this render pass
         */
        const std::vector<ResourceID>& GetUniformBufferWrites() const;

        /**
         * @brief Gets the explicit dependencies to this render pass
         * @return The explicit dependencies to this render pass
         */
        const std::vector<RenderPassID>& GetExplicitDependencies() const;

        /**
         * @brief Executes the render pass' rendering code
         */
        void Execute(RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) const { m_Callback(renderPassGraphExecutionContext, sharedFrameContext); }

        /**
         * @brief Gets the resource dimensions of attachments being written to by the render pass
         */
        Vec3 GetWriteAttachmentDimensions() const;

        /**
         * @brief Gets the name of this render pass
         */
        const std::string_view& GetName() const;

        /**
         * @brief Equality operator for render passes
         */
        bool operator==(const RenderGraphPass& other) const noexcept;

    private:

        // All attachments created by this render pass
        std::vector<ResourceID> m_AllResourceAccesses;
        std::vector<RenderPassID> m_ExplicitDependencies;
        Vec3 m_WriteAttachmentDimensions;

        // All attachments linked to this render pass
        std::vector<ResourceID> m_StandardTextureReads;
        std::vector<ResourceID> m_StandardTextureWrites;
        std::vector<ResourceID> m_StorageTextureReads;
        std::vector<ResourceID> m_StorageTextureWrites;
        std::vector<ResourceID> m_StorageBufferReads;
        std::vector<ResourceID> m_StorageBufferWrites;
        std::vector<ResourceID> m_UniformBufferReads;
        std::vector<ResourceID> m_UniformBufferWrites;


        // Name of render pass that the render pass can be referenced by
        std::string_view m_Name;

        // The callback that will execute the rendering code for the render pass
        std::function<void(RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext)> m_Callback;
    };

}
