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
         * @brief Describes an attachment that is created by this render pass
         * @warning The AttachmentDescription member is modified during render graph creation. Do not rely on the image layouts, load ops, and store ops staying the same.
         */
        struct LocalAttachment
        {
            AttachmentDescription AttachmentDescription;
            std::string_view Name;
            ImageLayout OptimalImageLayout;
            ImageLayout InitialLayout;
            AttachmentType AttachmentType;
            ImageLayout LastKnownLayout;

            bool operator==(const LocalAttachment& other) const noexcept = default;
        };

        /**
         * @brief Describes an attachment that is used as an input by this render pass from another render pass
         */
        struct ExternalResource
        {
            RenderGraphPass* OwningPass;
            std::string_view Name;
            ImageLayout OptimalImageLayout;

            bool operator==(const ExternalResource& other) const noexcept;
        };

        struct RenderPassStorageImageDescription
        {
            ImageFormat Format;
            TextureType TextureType = TextureType::IMAGE_2D;
            ImageUsageFlags UsageFlags;
            UVec2 Dimensions;
            uint32 LayerCount = 1;
            uint32 MipMapCount = 1;
            bool GenerateMipMaps = false;
            SampleCount MSAASampleCount = SampleCount::SAMPLE_1_BIT;
            std::string_view Name = "";
        };

        struct RenderPassBufferDescription
        {
            uint32 Length;
            GPUMemoryType MemoryType;
            std::string_view Name = "";
            RenderGraphBufferType BufferType;
        };

        /**
         * @brief Constructor for RenderGraphPass
         * @param resourceDimensions The resource dimensions for the textures being used as write attachments in the render pass. X and Y are dimensions in the textures, and Z is the number of layers in the textures
         * @param name The name for the render graph pass (should be unique in render graph)
         * @param callback Callback that will actually execute on the render pass and make the API calls
         */
        explicit RenderGraphPass(Vec3 resourceDimensions, const std::string_view& name, const std::function<void(RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext)>& callback);

        /**
         * @brief Links an attachment from another render pass to use as read input in this render pass
         * @param owningSubpass Subpass that owns the attachment
         * @param name Name of the attachment from owningSubpass
         * @param optimalImageLayout The optimal image layout to put the attachment in when this render pass is executed
         * @post  The owningSubpass pointer should remain valid until the render graph is built (@ref RenderGraph::EndBuildingRenderGraph is called)
         */
        void ReadStandardTexture(RenderGraphPass* owningSubpass, const std::string_view& name, ImageLayout optimalImageLayout);

        /**
         * @brief Links an attachment from another render pass to use as input in this render pass
         * @param owningSubpass Subpass that owns the attachment
         * @param name Name of the attachment from owningSubpass
         * @param optimalImageLayout The optimal image layout to put the attachment in when this render pass is executed
         * @post  The owningSubpass pointer should remain valid until the render graph is built (@ref RenderGraph::EndBuildingRenderGraph is called)
         */
        void WriteStandardTexture(RenderGraphPass* owningSubpass, const std::string_view& name, ImageLayout optimalImageLayout);

        /**
         * @brief Links an storage texture from another render pass to use as input in this render pass
         * @param owningSubpass Subpass that owns the attachment
         * @param name Name of the attachment from owningSubpass
         * @post  The owningSubpass pointer should remain valid until the render graph is built (@ref RenderGraph::EndBuildingRenderGraph is called)
         */
        void ReadStorageTexture(RenderGraphPass* owningSubpass, const std::string_view& name);

        /**
         * @brief Links an storage texture from another render pass to use as input in this render pass
         * @param owningSubpass Subpass that owns the attachment
         * @param name Name of the attachment from owningSubpass
         * @post  The owningSubpass pointer should remain valid until the render graph is built (@ref RenderGraph::EndBuildingRenderGraph is called)
         */
        void WriteStorageTexture(RenderGraphPass* owningSubpass, const std::string_view& name);

        /**
         * @brief Links an storage buffer from another render pass to use as input in this render pass
         * @param owningSubpass Subpass that owns the attachment
         * @param name Name of the attachment from owningSubpass
         * @post  The owningSubpass pointer should remain valid until the render graph is built (@ref RenderGraph::EndBuildingRenderGraph is called)
         */
        void ReadStorageBuffer(RenderGraphPass* owningSubpass, const std::string_view& name);

        /**
         * @brief Links an storage buffer from another render pass to use as input in this render pass
         * @param owningSubpass Subpass that owns the attachment
         * @param name Name of the attachment from owningSubpass
         * @post  The owningSubpass pointer should remain valid until the render graph is built (@ref RenderGraph::EndBuildingRenderGraph is called)
         */
        void WriteStorageBuffer(RenderGraphPass* owningSubpass, const std::string_view& name);

        /**
         * @brief Links an storage texture from another render pass to use as input in this render pass
         * @param owningSubpass Subpass that owns the attachment
         * @param name Name of the attachment from owningSubpass
         * @post  The owningSubpass pointer should remain valid until the render graph is built (@ref RenderGraph::EndBuildingRenderGraph is called)
         */
        void ReadUniformBuffer(RenderGraphPass* owningSubpass, const std::string_view& name);

        /**
         * @brief Links an uniform buffer from another render pass to use as input in this render pass
         * @param owningSubpass Subpass that owns the attachment
         * @param name Name of the attachment from owningSubpass
         * @post  The owningSubpass pointer should remain valid until the render graph is built (@ref RenderGraph::EndBuildingRenderGraph is called)
         */
        void WriteUniformBuffer(RenderGraphPass* owningSubpass, const std::string_view& name);

        /**
         * @brief Creates a color attachment and adds it to the render pass
         * @param attachmentDescription The description of the attachment to be created
         * @param name Name of the attachment
         * @param optimalImageLayout The optimal image layout to put the attachment in when this render pass is executed
         */
        void CreateColorAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout);

        /**
         * @brief Creates a resolve attachment and adds it to the render pass
         * @param attachmentDescription The description of the attachment to be created
         * @param name Name of the attachment
         * @param optimalImageLayout The optimal image layout to put the attachment in when this render pass is executed
         */
        void CreateResolveAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout);

        /**
         * @brief Creates a depth stencil attachment and adds it to the render pass
         * @param attachmentDescription The description of the attachment to be created
         * @param name Name of the attachment
         * @param optimalImageLayout The optimal image layout to put the attachment in when this render pass is executed
         */
        void CreateDepthStencilAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout);

        /**
         * @brief Creates a storage image and adds it to the descriptor set
         * @param storageImageDescription The description of the storage image to be created
         * @param name Name of the storage image
         */
        void CreateStorageImage(const RenderPassStorageImageDescription& storageImageDescription, const std::string_view& name);

        /**
         * @brief Creates a storage buffer and adds it to the descriptor set
         * @param size The length of the buffer to create
         * @param memoryType The GPU memory type to create the buffer with
         * @param name Name of the storage buffer
         */
        void CreateStorageBuffer(uint32 size, GPUMemoryType memoryType, const std::string_view& name);

        /**
         * @brief Creates a uniform buffer and adds it to the descriptor set
         * @param size The length of the buffer to create
         * @param memoryType The GPU memory type to create the buffer with
         * @param name Name of the uniform buffer
         */
        void CreateUniformBuffer(uint32 size, GPUMemoryType memoryType, const std::string_view& name);

        /**
         * @brief Adds a dependency to this render pass
         * @param renderPass The render pass that the instance is dependent on
         */
        void AddDependency(RenderGraphPass* renderPass);

        /**
         * @brief Gets the attachments created by this render pass
         * @return The attachments created by this render pass
         * @note This is left non-const so attachment descriptions can be modified by the render graph for automatic barrier transition
         */
        std::vector<LocalAttachment>& GetLocalAttachments() { return m_LocalAttachments; }

        /**
         * @brief Gets the attachments created by this render pass
         * @return The attachments created by this render pass
         */
        const std::vector<LocalAttachment>& GetLocalAttachments() const { return m_LocalAttachments; }

        /**
         * @brief Gets the color attachment indices that were created by this render pass
         * @return The color attachment indices
         */
        const std::vector<AttachmentIndex>& GetColorAttachments() const { return m_ColorAttachments; }

        /**
         * @brief Gets the read input attachments that were linked to this render pass
         * @return The read input attachments linked to this render pass
         * @note This is left non-const so it can be modified by the render graph for memory safety reasons
         */
        std::vector<ExternalResource>& GetExternalStandardTextureReads() { return m_StandardTextureReadAttachments; }

        /**
         * @brief Gets the read input attachments that were linked to this render pass
         * @return The read input attachments linked to this render pass
         */
        const std::vector<ExternalResource>& GetExternalStandardTextureReads() const { return m_StandardTextureReadAttachments; }

        /**
         * @brief Gets the write input attachments that were linked to this render pass
         * @return The write input attachments linked to this render pass
         * @note This is left non-const so it can be modified by the render graph for memory safety reasons
         */
        std::vector<ExternalResource>& GetExternalStandardTextureWrites() { return m_StandardTextureWriteAttachments; }

        /**
         * @brief Gets the write input attachments that were linked to this render pass
         * @return The write input attachments linked to this render pass
         */
        const std::vector<ExternalResource>& GetExternalStandardTextureWrites() const { return m_StandardTextureWriteAttachments; }

        /**
         * @brief Gets the read storage textures that were linked to this render pass
         * @return The read storage textures linked to this render pass
         * @note This is left non-const so it can be modified by the render graph for owning subpass memory lifetime reasons
         */
        std::vector<ExternalResource>& GetExternalStorageTextureReads() { return m_ExternalStorageTextureReads; }

        /**
         * @brief Gets the read storage textures that were linked to this render pass
         * @return The read storage textures linked to this render pass
         */
        const std::vector<ExternalResource>& GetExternalStorageTextureReads() const { return m_ExternalStorageTextureReads; }

        /**
         * @brief Gets the write storage textures that were linked to this render pass
         * @return The write storage textures linked to this render pass
         * @note This is left non-const so it can be modified by the render graph for owning subpass memory lifetime reasons
         */
        std::vector<ExternalResource>& GetExternalStorageTextureWrites() { return m_ExternalStorageTextureWrites; }

        /**
         * @brief Gets the write storage textures that were linked to this render pass
         * @return The write storage textures linked to this render pass
         */
        const std::vector<ExternalResource>& GetExternalStorageTextureWrites() const { return m_ExternalStorageTextureWrites; }

        /**
         * @brief Gets the read storage buffers that were linked to this render pass
         * @return The read storage buffers linked to this render pass
         * @note This is left non-const so it can be modified by the render graph for owning subpass memory lifetime reasons
         */
        std::vector<ExternalResource>& GetExternalStorageBufferReads() { return m_ExternalStorageBufferReads; }

        /**
         * @brief Gets the read storage buffers that were linked to this render pass
         * @return The read storage buffers linked to this render pass
         */
        const std::vector<ExternalResource>& GetExternalStorageBufferReads() const { return m_ExternalStorageBufferReads; }

        /**
         * @brief Gets the write storage buffers that were linked to this render pass
         * @return The write storage buffers linked to this render pass
         * @note This is left non-const so it can be modified by the render graph for owning subpass memory lifetime reasons
         */
        std::vector<ExternalResource>& GetExternalStorageBufferWrites() { return m_ExternalStorageBufferWrites; }

        /**
         * @brief Gets the write storage buffers that were linked to this render pass
         * @return The write storage buffers linked to this render pass
         */
        const std::vector<ExternalResource>& GetExternalStorageBufferWrites() const { return m_ExternalStorageBufferWrites; }

        /**
         * @brief Gets the read uniform buffers that were linked to this render pass
         * @return The read uniform buffers linked to this render pass
         * @note This is left non-const so it can be modified by the render graph for owning subpass memory lifetime reasons
         */
        std::vector<ExternalResource>& GetExternalUniformBufferReads() { return m_ExternalUniformBufferReads; }

        /**
         * @brief Gets the read uniform buffers that were linked to this render pass
         * @return The read uniform buffers linked to this render pass
         */
        const std::vector<ExternalResource>& GetExternalUniformBufferReads() const { return m_ExternalUniformBufferReads; }

        /**
         * @brief Gets the write uniform buffers that were linked to this render pass
         * @return The write uniform buffers linked to this render pass
         * @note This is left non-const so it can be modified by the render graph for owning subpass memory lifetime reasons
         */
        std::vector<ExternalResource>& GetExternalUniformBufferWrites() { return m_ExternalUniformBufferWrites; }

        /**
         * @brief Gets the write uniform buffers that were linked to this render pass
         * @return The write uniform buffers linked to this render pass
         */
        const std::vector<ExternalResource>& GetExternalUniformBufferWrites() const { return m_ExternalUniformBufferWrites; }

        /**
         * @brief Gets the resolve attachment indices that were created by this render pass
         * @return The resolve attachment indices
         */
        const std::vector<AttachmentIndex>& GetResolveAttachments() const { return m_ResolveAttachments; }

        /**
         * @brief Gets the depth-stencil attachment index that was created by this render pass
         * @return The depth-stencil attachment index
         */
        AttachmentIndex GetDepthAttachment() const { return m_DepthStencilAttachment; }

        /**
         * @brief Gets the locally-created storage texture descriptions
         * @return The locally-created storage texture descriptions
         */
        const std::vector<RenderPassStorageImageDescription>& GetLocalStorageTextures() const;

        /**
         * @brief Gets the locally-created storage and uniform buffer descriptions
         * @return The locally-created storage buffer descriptions
         */
        const std::vector<RenderPassBufferDescription>& GetLocalBuffers() const;

        /**
         * @brief Gets an attachment or resource created by this render pass by name
         * @return The attachment index of the attachment
         * @note Do not assume it is always a local render pass attachment. It can also be a storage texture, storage buffer, or uniform buffer.
         */
        AttachmentIndex GetLocalResource(const std::string_view& name) const;

        /**
         * @brief Gets the explicit dependencies to this render pass
         * @return The explicit dependencies to this render pass
         */
        std::vector<RenderGraphPass*> GetExplicitDependencies() const { return m_ExplicitDependencies; }

        /**
         * @brief Gets the explicit dependencies to this render pass
         * @return The explicit dependencies to this render pass
         * @note This is left non-const so it can be modified by the render graph for memory safety reasons
         */
        std::vector<RenderGraphPass*> GetExplicitDependencies() { return m_ExplicitDependencies; }

        /**
         * @brief Executes the render pass' rendering code
         */
        void Execute(RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) const { m_Callback(renderPassGraphExecutionContext, sharedFrameContext); }

        /**
         * @brief Gets the resource dimensions of attachments being written to by the render pass
         */
        Vec3 GetWriteAttachmentDimensions() const { return m_WriteAttachmentDimensions; }

        /**
         * @brief Gets the name of this render pass
         */
        const std::string_view& GetName() const { return m_Name; }

        /**
         * @brief Equality operator for render passes
         */
        bool operator==(const RenderGraphPass& other) const noexcept;

    private:

        // All attachments created by this render pass
        std::vector<LocalAttachment> m_LocalAttachments;
        std::vector<RenderGraphPass*> m_ExplicitDependencies;
        Vec3 m_WriteAttachmentDimensions;

        // All attachments linked to this render pass
        std::vector<ExternalResource> m_StandardTextureReadAttachments;
        std::vector<ExternalResource> m_StandardTextureWriteAttachments;

        // Indices to m_Attachments that organize attachments into their attachment types
        std::vector<AttachmentIndex> m_ColorAttachments;
        std::vector<AttachmentIndex> m_ResolveAttachments;
        AttachmentIndex m_DepthStencilAttachment{NullAttachmentIndex};

        // Other resource types
        std::vector<RenderPassStorageImageDescription> m_StorageImages;
        std::vector<RenderPassBufferDescription> m_Buffers;
        std::vector<ExternalResource> m_ExternalStorageTextureReads;
        std::vector<ExternalResource> m_ExternalStorageTextureWrites;
        std::vector<ExternalResource> m_ExternalStorageBufferReads;
        std::vector<ExternalResource> m_ExternalStorageBufferWrites;
        std::vector<ExternalResource> m_ExternalUniformBufferReads;
        std::vector<ExternalResource> m_ExternalUniformBufferWrites;

        // Name of render pass that the render pass can be referenced by
        std::string_view m_Name;

        // The callback that will execute the rendering code for the render pass
        std::function<void(RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext)> m_Callback;
    };

}
