/**
* @file MetalCommandBuffer.h
* @author Andrew Fagan
* @date 5/24/26
*/

#pragma once

#include "Metal/MTL4CommandEncoder.hpp"
#include "Metal/MTL4ComputeCommandEncoder.hpp"
#include "Metal/MTL4RenderCommandEncoder.hpp"
#include "Renderer/RHI/Resources/CommandBuffer.h"

#include "Metal/MTLDevice.hpp"

namespace Astral {

    /**
    * @brief Information to create a Metal command buffer from
    */
    struct MetalCommandBufferDesc
    {
        MTL::Device* Device;
    };

    /**
    * @brief Describes the type of Metal command encoder
    */
    enum class EncodingType
    {
        NONE,
        RENDER,
        COMPUTE
    };

    /**
     * @brief Wraps Metal command buffer operations
     */
    class MetalCommandBuffer : public CommandBuffer
    {
    public:

        MetalCommandBuffer(const MetalCommandBufferDesc& commandBufferDesc);
        ~MetalCommandBuffer() override;

        /**
         * @brief Opens command recording for the command buffer
         */
        void BeginRecording() override;

        /**
         * @brief Ends command recording for the command buffer
         */
        void EndRecording() override;

        /**
         * @brief Resets the command buffer
         */
        void Reset() override;

        /**
         * @brief Binds the given pipeline
         * @param pipeline The pipeline to bind
         */
        void BindPipeline(const PipelineStateHandle& pipeline) override;

        /**
         * @brief Binds the given descriptor set at the given binding
         * @param descriptorSet The descriptor set to bind
         * @param binding The bind slot to use
         */
        void BindDescriptorSet(const DescriptorSetHandle& descriptorSet, uint32 binding) override;

        /**
         * @brief Binds the given vertex buffer
         * @param vertexBuffer The vertex buffer to bind
         */
        void BindVertexBuffer(const VertexBufferHandle& vertexBuffer) override;

        /**
         * @brief Binds the given index buffer
         * @param indexBuffer The index buffer to bind
         */
        void BindIndexBuffer(const IndexBufferHandle& indexBuffer) override;

        /**
         * @brief Sets the viewport and scissor dimensions through the dynamic pipeline states
         * @param dimensions The dimensions to set
         */
        void SetViewportAndScissor(UVec2 dimensions) override;

        /**
         * @brief Begins a render pass using the given frame buffer
         * @param renderPassHandle The render pass being used
         * @param attachmentResources The frame buffer to use with the render pass
         */
        void BeginRenderPass(const RenderPassHandle& renderPassHandle, const std::vector<AttachmentResource>& attachmentResources) override;

        /**
         * @brief Indicates the end of the render pass
         */
        void EndRenderPass() override;

        /**
         * @brief Draws the elements of the bound vertex buffer using the indices of the bound index buffer
         * @param indexBufferHandle The index buffer currently bound
         */
        void DrawElementsIndexed(const IndexBufferHandle& indexBufferHandle) override;

        /**
         * @brief Draws a given number of instances of elements from the bound vertex buffer and index buffer
         * @param indexBufferHandle The index buffer currently bound
         * @param numberOfInstances The number of instances to draw
         */
        void DrawElementsInstanced(const IndexBufferHandle& indexBufferHandle, uint32 numberOfInstances) override;

        /**
         * @brief Dispatches a compute shader based on the bound compute pipeline
         * @param groupCountX The number of groups in the X dimension
         * @param groupCountY The number of groups in the Y dimension
         * @param groupCountZ The number of groups in the Z dimension
         */
        void Dispatch(uint32 groupCountX, uint32 groupCountY, uint32 groupCountZ) override;

        /**
         * @brief Sets the push constant data into the command buffer
         * @param data The data to copy to the push constant buffer
         * @param sizeInBytes The number of bytes to copy from the data parameter
         */
        void PushConstants(void* data, uint32 sizeInBytes) override;

        /**
         * @brief Inserts a pipeline barrier into the command buffer
         * @param pipelineBarrier The definition of the pipeline barrier to insert
         */
        void SetPipelineBarrier(const PipelineBarrier& pipelineBarrier) override;

        /**
         * @brief Begins a debug label
         * @param label The label name
         * @param color The label color shown in the graphics debugger software
         */
        void BeginLabel(const std::string_view& label, Vec4 color) override;

        /**
         * @brief Ends the debug label
         */
        void EndLabel() override;

        /**
         * @brief Inserts a debug marker into the command buffer
         * @param label The marker name
         * @param color The marker color shown in the graphics debugger software
         */
        void InsertMarker(const std::string_view& label, Vec4 color) override;

        /**
         * @brief Gets the native command buffer object
         * @return The native command buffer object
         */
        void* GetNativeHandle() override;

        /**
         * @brief Gets the render command encoder of the command buffer
         * @return The render command encoder of command buffer (this can be nullptr if the render encoder is not active)
         */
        MTL4::RenderCommandEncoder* GetRenderCommandEncoder();

        /**
         * @brief Gets the compute command encoder of the command buffer
         * @return The compute command encoder of command buffer (this can be nullptr if the compute encoder is not active)
         */
        MTL4::ComputeCommandEncoder* GetComputeCommandEncoder();

    private:

        /**
         * @brief Creates and stores a Metal 4 command buffer
         */
        void CreateCommandBuffer();

        /**
         * @brief Releases the stored Metal 4 command buffer
         */
        void ReleaseCommandBuffer();

        /**
         * @brief Acquires a Metal 4 command allocator from the Metal rendering context
         */
        void AcquireCommandAllocator();

        /**
         * @brief Releases the command allocator back to the Metal rendering context
         */
        void ReleaseCommandAllocator();

        /**
         * @brief Creates the argument table for the command buffer
         */
        void CreateArgumentTable();

        /**
         * @brief Releases the command buffer argument table
         */
        void ReleaseArgumentTable();

        /**
         * @brief Creates a compute encoder and starts a compute pass
         */
        void BeginComputeEncoder();

        /**
         * @brief Ends the current compute encoder and compute pass
         */
        void EndComputeEncoder();

        /**
         * @brief Flushes the deferred pipeline barriers and resets the pipeline barrier flag states
         */
        void FlushQueuePipelineBarrier(MTL4::CommandEncoder* commandEncoder);


        MTL::Device* m_Device;
        MTL4::CommandBuffer* m_CommandBuffer;
        MTL4::CommandAllocator* m_CommandAllocator;
        NS::AutoreleasePool* m_CommandBufferRecordingAutoreleasePool;

        MTL4::ComputeCommandEncoder* m_ComputeCommandEncoder;
        MTL4::RenderCommandEncoder* m_RenderCommandEncoder;
        NS::AutoreleasePool* m_EncoderAutoreleasePool;
        EncodingType m_ActiveEncodingType;

        PipelineStateHandle m_BoundPipeline;
        IndexBufferHandle m_BoundIndexBuffer;
        VertexBufferHandle m_BoundVertexBuffer;
        std::vector<DescriptorSetHandle> m_BoundDescriptorSets;
        UVec2 m_SetViewport;

        MTL4::ArgumentTable* m_ArgumentTable;
        std::vector<BufferHandle> m_PushConstants;
        uint32 m_CurrentPushConstantBufferOffset = 0;

        bool m_IsPipelineBarrierFlagsDirty;
        MTL::Stages m_PipelineBarrierBeforeStages;
        MTL::Stages m_PipelineBarrierAfterStages;
    };

}
