/**
* @file RenderGraph.h
* @author Andrew Fagan
* @date 7/7/2025
*/

#pragma once

#include "Core/Containers/DirectedGraph.h"
#include "Renderer/Common/SceneRendererTypes.h"
#include "Renderer/RHI/Resources/Texture.h"
#include "Renderer/RHI/Resources/DescriptorSet.h"
#include "Renderer/RHI/Resources/CommandBuffer.h"
#include "RenderGraphPass.h"

#include <vector>
#include <set>


namespace Astral {

    using PassIndex = uint8;
    static constexpr PassIndex NullRenderPassIndex = -1;

    /**
     * @brief Manages the creation and execution of a render graph consisting of multiple render passes.
     *        Provides methods to build, execute, and resize render graph resources.
     */
    class RenderGraph
    {
    public:

        struct StorageImageDescription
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

        /**
         * @brief Marks the beginning of calls to collect render passes and other information to build the render graph
         * @param maxFramesInFlight The max frames in flight
         * @param debugName A name to assign to the graph that is used to label graph operators with
         * @post  @ref EndBuildingRenderGraph is called after all passes and output images are added to create the render graph
         * @warning This invalidates any previous render graph built in this instance
         */
        void BeginBuildingRenderGraph(uint32 maxFramesInFlight, const std::string_view& debugName = "Untitled Render Graph");

        /**
         * @brief Creates a color attachment and adds it to the render pass
         * @param attachmentDescription The description of the attachment to be created
         * @param name Name of the attachment
         * @param optimalImageLayout The optimal image layout to put the attachment in when this render pass is executed
         */
        ResourceID CreateColorAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout);

        /**
         * @brief Creates a resolve attachment and adds it to the render pass
         * @param attachmentDescription The description of the attachment to be created
         * @param name Name of the attachment
         * @param optimalImageLayout The optimal image layout to put the attachment in when this render pass is executed
         */
        ResourceID CreateResolveAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout);

        /**
         * @brief Creates a depth stencil attachment and adds it to the render pass
         * @param attachmentDescription The description of the attachment to be created
         * @param name Name of the attachment
         * @param optimalImageLayout The optimal image layout to put the attachment in when this render pass is executed
         */
        ResourceID CreateDepthStencilAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout);

        /**
         * @brief Creates a storage image and adds it to the descriptor set
         * @param storageImageDescription The description of the storage image to be created
         * @param name Name of the storage image
         */
        ResourceID CreateStorageImage(const StorageImageDescription& storageImageDescription, const std::string_view& name);

        /**
         * @brief Creates a storage buffer and adds it to the descriptor set
         * @param size The length of the buffer to create
         * @param memoryType The GPU memory type to create the buffer with
         * @param name Name of the storage buffer
         */
        ResourceID CreateStorageBuffer(uint32 size, GPUMemoryType memoryType, const std::string_view& name);

        /**
         * @brief Creates a uniform buffer and adds it to the descriptor set
         * @param size The length of the buffer to create
         * @param memoryType The GPU memory type to create the buffer with
         * @param name Name of the uniform buffer
         */
        ResourceID CreateUniformBuffer(uint32 size, GPUMemoryType memoryType, const std::string_view& name);

        /**
         * @brief Adds a render pass to the render graph
         * @param pass The render pass to add to the graph
         * @pre   @ref BeginBuildingRenderGraph is called first
         */
        RenderPassID AddPass(const RenderGraphPass& pass);

        /**
         * @brief Sets the final render pass of the render graph
         * @param renderPassID The render pass ID of the final render pass
         * @pre   @ref BeginBuildingRenderGraph is called first
         */
        void SetFinalRenderPass(RenderPassID renderPassID);

        /**
         * @brief Sets the output of the render graph to a specific attachment in a render pass
         * @param resourceID The render pass that the output attachment is in
         * @param outputAttachmentDimensions The dimensions of the output attachment
         */
        void SetOutputAttachment(ResourceID resourceID, UVec2 outputAttachmentDimensions);

        /**
         * @brief Ends the building of the render graph and compiles the render graph
         * @pre   @ref BeginBuildingRenderGraph is called first
         */
        void EndBuildingRenderGraph();

        /**
         * @brief Starts running the render passes in the graph
         * @param sharedFrameContext The command buffer to record render commands generated by the render graph passes into
         * @param swapchainImageIndex The swapchain image index acquired this frame
         * @param outputAttachmentTexture
         * @note  Barriers and layout transitions happen automatically between render passes if needed
         * @pre   @ref EndBuildingRenderGraph is called first to create render graph and its resources
         */
        const std::vector<CommandBufferHandle>& Execute(SharedFrameContext& sharedFrameContext,
                                                        uint32 swapchainImageIndex,
                                                        const TextureHandle& outputAttachmentTexture);

        /**
         * @brief Recreates the render graph resources (textures, framebuffers, and descriptor sets)
         * @param outputAttachmentDimensions The new dimensions of the output attachment
         * @pre   @ref EndBuildingRenderGraph is called first to create render graph and its resources
         */
        void ResizeResources(UVec2 outputAttachmentDimensions);

        /**
         * @brief Clears any held resources from previous render graphs
         * @pre   @ref EndBuildingRenderGraph is called first to create render graph and its resources
         */
        void ClearResourceHold();

    private:

        /**
         * @brief Contains the resources for a render pass to be executed
         */
        struct RenderPassResources
        {
            DescriptorSetHandle DescriptorSet;
            std::vector<AttachmentResource> RenderPassAttachmentResources;
        };

        struct RenderPassBufferDescription
        {
            uint32 Length;
            GPUMemoryType MemoryType;
            std::string_view Name = "";
            RenderGraphBufferType BufferType;
        };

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

        enum class ResourceType
        {
            STANDARD_TEXTURE,
            STORAGE_TEXTURE,
            STORAGE_BUFFER,
            UNIFORM_BUFFER
        };

        using InternalResourceID = uint32;
        static constexpr InternalResourceID NullResourceID = -1;


        struct ResourceMapping
        {
            ResourceType ResourceType;
            InternalResourceID ResourceIndex;
        };

        enum class AccessType
        {
            NONE,
            READ,
            WRITE
        };

        struct ResourceState
        {
            AccessType CurrentAccess = AccessType::NONE;
            AccessType PreviousAccess = AccessType::NONE;
            RenderPassID FirstAccessRenderPass = NullRenderPassID;
            RenderPassID FinalAccessRenderPass = NullRenderPassID;
            bool IsCurrentRenderPassLastAccess = false;
        };

        /**
         * @brief Builds the directed acyclic render graph
         * @details The edges in the graph represent a dependency between render passes
         */
        void BuildRenderGraph();

        /**
         * @brief Figures out the execution order of all the render passes
         * @details Does a topological sort to figure out the render passes that don't have a dependency to run first
         */
        void SolveRenderPassExecutionOrder();

        /**
         * @brief Manages the layout transitions of attachments between render passes
         */
        void CompileResourceStates();

        /**
         * @brief Manages the synchronization before execution of a render graph pass
         */
        void SynchronizeResources(CommandBufferHandle commandBuffer, const RenderGraphPass& pass, uint32 swapchainImageIndex);

        /**
         * @brief Updates the output attachment resource references with the current frame's output attachment texture
         */
        void UpdateOutputAttachmentResourceReferences(const TextureHandle& outputAttachmentTexture, uint32 swapchainImageIndex);

        /**
         * @brief Creates the RHI render pass object for each render pass
         */
        void BuildRenderPassObjects();

        /**
         * @brief Creates the RHI render pass object for each render pass
         */
        void BuildRenderGraphResources();

        /**
         * @brief Creates the attachment textures for all render passes in the Render Graph
         */
        void BuildRenderPassAttachmentTextures();

        /**
         * @brief Creates the storage textures for all render passes in the Render Graph
         */
        void BuildRenderPassStorageTextures();

        /**
         * @brief Creates the buffers for all render passes in the Render Graph
         */
        void BuildRenderPassBuffers();

        /**
        * @brief Builds the render pass attachment resources for all render passes in the Render Graph
        */
        void BuildRenderPassAttachmentResources(PassIndex renderPassIndex);

        /**
         * @brief Creates the descriptor sets for all render passes in the Render Graph
         */
        void BuildRenderPassDescriptorSets(PassIndex renderPassIndex);

        /**
         * @brief Gets the render pass index from a @ref RenderGraphPass instance
         */
        PassIndex GetRenderPassIndex(const RenderGraphPass& pass);

        /**
         * @brief Adds the current render graph resources to the render graph resources hold
         */
        void AddRenderGraphResourcesToHold();

        /**
         * @brief Updates the render graph resources hold by removing resources from the hold when necessary
         */
        void UpdateRenderGraphResourcesHold();


        /**
         * @brief Contains all the resources for each render pass in the render graph
         */
        using RenderGraphResources = std::vector<std::vector<RenderPassResources>>;


        // Contains all the render graph passes that were added to the graph
        std::vector<RenderGraphPass> m_Passes;


        // The graph used to figure out dependencies between render graph and to cull non-contributing render passes
        DirectedGraph<PassIndex> m_RenderGraph;
        std::vector<DirectedGraph<PassIndex>::Vertex> m_RenderPassNodes;


        // Resources
        std::vector<ResourceMapping> m_ResourceMappings;

        std::vector<LocalAttachment> m_AttachmentResourceDescriptions;
        std::vector<RenderPassBufferDescription> m_BufferResourceDescriptions;
        std::vector<StorageImageDescription> m_StorageTextureResourceDescriptions;

        std::vector<std::vector<TextureHandle>> m_AttachmentTextures; // ResourceID -> Swapchain Buffered Textures (Number of Textures = Number of Swapchain Images)
        std::vector<std::vector<TextureHandle>> m_StorageTextures;
        std::vector<std::vector<BufferHandle>> m_Buffers;


        // Dependency Tracking
        std::vector<std::vector<ResourceState>> m_ResourceStatesByRenderPass;
        std::set<ResourceID> m_AllResourcesUsed;


        // Contains the order of render passes to execute in such that dependencies are ran first
        std::vector<PassIndex> m_ExecutionOrder;
        // Contains the RHI objects needed to execute all render passes that are in the execution order
        std::vector<RenderPassHandle> m_RenderPasses;
        RenderGraphResources m_RenderPassResources;
        uint32 m_MaxFramesInFlight{0};

        std::vector<std::vector<CommandBufferHandle>> m_RenderPassCommandBuffers;

        // Vectors to hold render graph resources after a resize, so they don't get deleted while being used on the gpu
        std::vector<std::vector<std::vector<TextureHandle>>> m_AttachmentTexturesHold;
        std::vector<std::vector<std::vector<TextureHandle>>> m_StorageTexturesHold;
        std::vector<std::vector<std::vector<BufferHandle>>> m_BuffersHold;
        std::vector<std::vector<RenderPassHandle>> m_RenderPassesHold;
        std::vector<RenderGraphResources> m_RenderPassResourcesHold;
        std::vector<uint32> m_FramesTillClear;


        // The render pass and attachment where the output textures should be used instead of creating new textures
        ResourceID m_OutputResourceID{NullResourceID};
        RenderPassID m_OutputRenderPassID{NullRenderPassID};
        UVec2 m_OutputAttachmentDimensions{0};


        // Debug name for the render graph
        std::string_view m_DebugName;
        uint64 m_ResourceBatchNumber = 0;
    };

}

