/**
* @file RenderGraph.cpp
* @author Andrew Fagan
* @date 7/7/2025
*/

#include "RenderGraph.h"

#include "Core/Utilities/Asserts.h"
#include "Renderer/RHI/RendererAPI.h"

#include <stack>
#include <unordered_set>
#include <ranges>

namespace Astral {

    void RenderGraph::BeginBuildingRenderGraph(uint32 maxFramesInFlight, const std::string_view& debugName)
    {
        PROFILE_SCOPE("RenderGraph::BeginBuildingRenderGraph")

        m_DebugName = debugName;
        m_MaxFramesInFlight = maxFramesInFlight;

        AddRenderGraphResourcesToHold();

        m_Passes.clear();

        m_RenderGraph = DirectedGraph<PassIndex>();
        m_RenderPassNodes.clear();

        m_ExecutionOrder.clear();

        m_RenderPasses.clear();
        m_RenderPassResources.clear();

        m_OutputRenderPassID = NullRenderPassID;
        m_OutputResourceID = NullResourceID;


        m_ResourceMappings.clear();

        m_AttachmentResourceDescriptions.clear();
        m_BufferResourceDescriptions.clear();
        m_StorageTextureResourceDescriptions.clear();

        m_AttachmentTextures.clear();
        m_StorageTextures.clear();
        m_Buffers.clear();


        // Dependency Tracking
        m_ResourceStatesByRenderPass.clear();
        m_AllResourcesUsed.clear();

        m_OutputAttachmentDimensions = UVec2(0);

        m_RenderPassCommandBuffers.resize(m_MaxFramesInFlight);
    }


    ResourceID RenderGraph::CreateColorAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout)
    {
        LocalAttachment attachment = {
            .AttachmentDescription = attachmentDescription,
            .Name = name,
            .OptimalImageLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .InitialLayout = attachmentDescription.InitialLayout,
            .AttachmentType = AttachmentType::COLOR,
            .LastKnownLayout = attachmentDescription.InitialLayout
        };

        ResourceID resourceIndex = m_AttachmentResourceDescriptions.size();
        m_AttachmentResourceDescriptions.push_back(attachment);

        ResourceMapping resourceMapping = {
            .ResourceType = ResourceType::STANDARD_TEXTURE,
            .ResourceIndex = resourceIndex
        };

        m_ResourceMappings.push_back(resourceMapping);

        ResourceID resourceID = m_ResourceMappings.size() - 1;
        return resourceID;
    }


    ResourceID RenderGraph::CreateResolveAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout)
    {
        LocalAttachment attachment = {
            .AttachmentDescription = attachmentDescription,
            .Name = name,
            .OptimalImageLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .InitialLayout = attachmentDescription.InitialLayout,
            .AttachmentType = AttachmentType::RESOLVE,
            .LastKnownLayout = attachmentDescription.InitialLayout
        };

        ResourceID resourceIndex = m_AttachmentResourceDescriptions.size();
        m_AttachmentResourceDescriptions.push_back(attachment);

        ResourceMapping resourceMapping = {
            .ResourceType = ResourceType::STANDARD_TEXTURE,
            .ResourceIndex = resourceIndex
        };

        m_ResourceMappings.push_back(resourceMapping);

        ResourceID resourceID = m_ResourceMappings.size() - 1;
        return resourceID;
    }


    ResourceID RenderGraph::CreateDepthStencilAttachment(const AttachmentDescription& attachmentDescription, const std::string_view& name, ImageLayout optimalImageLayout)
    {
        LocalAttachment attachment = {
            .AttachmentDescription = attachmentDescription,
            .Name = name,
            .OptimalImageLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
            .InitialLayout = attachmentDescription.InitialLayout,
            .AttachmentType = AttachmentType::DEPTH_STENCIL,
            .LastKnownLayout = attachmentDescription.InitialLayout
        };

        ResourceID resourceIndex = m_AttachmentResourceDescriptions.size();
        m_AttachmentResourceDescriptions.push_back(attachment);

        ResourceMapping resourceMapping = {
            .ResourceType = ResourceType::STANDARD_TEXTURE,
            .ResourceIndex = resourceIndex
        };

        m_ResourceMappings.push_back(resourceMapping);

        ResourceID resourceID = m_ResourceMappings.size() - 1;
        return resourceID;
    }


    ResourceID RenderGraph::CreateStorageImage(const StorageImageDescription& storageImageDescription, const std::string_view& name)
    {
        m_StorageTextureResourceDescriptions.push_back(storageImageDescription);
        m_StorageTextureResourceDescriptions.back().Name = name;

        ResourceID resourceIndex = m_StorageTextureResourceDescriptions.size() - 1;

        ResourceMapping resourceMapping = {
            .ResourceType = ResourceType::STORAGE_TEXTURE,
            .ResourceIndex = resourceIndex
        };

        m_ResourceMappings.push_back(resourceMapping);

        ResourceID resourceID = m_ResourceMappings.size() - 1;
        return resourceID;
    }


    ResourceID RenderGraph::CreateStorageBuffer(uint32 size, GPUMemoryType memoryType, const std::string_view& name)
    {
        RenderPassBufferDescription storageBufferDescription = {
            .Length = size,
            .MemoryType = memoryType,
            .Name = name,
            .BufferType = RenderGraphBufferType::STORAGE
        };
        m_BufferResourceDescriptions.push_back(storageBufferDescription);

        ResourceID resourceIndex = m_BufferResourceDescriptions.size() - 1;

        ResourceMapping resourceMapping = {
            .ResourceType = ResourceType::STORAGE_BUFFER,
            .ResourceIndex = resourceIndex
        };

        m_ResourceMappings.push_back(resourceMapping);

        ResourceID resourceID = m_ResourceMappings.size() - 1;
        return resourceID;
    }


    ResourceID RenderGraph::CreateUniformBuffer(uint32 size, GPUMemoryType memoryType, const std::string_view& name)
    {
        RenderPassBufferDescription uniformBufferDescription = {
            .Length = size,
            .MemoryType = memoryType,
            .Name = name,
            .BufferType = RenderGraphBufferType::UNIFORM
        };

        m_BufferResourceDescriptions.push_back(uniformBufferDescription);

        ResourceID resourceIndex = m_BufferResourceDescriptions.size() - 1;

        ResourceMapping resourceMapping = {
            .ResourceType = ResourceType::UNIFORM_BUFFER,
            .ResourceIndex = resourceIndex
        };

        m_ResourceMappings.push_back(resourceMapping);

        ResourceID resourceID = m_ResourceMappings.size() - 1;
        return resourceID;
    }


    RenderPassID RenderGraph::AddPass(const RenderGraphPass& pass)
    {
        RenderPassID passID = m_Passes.size();
        m_Passes.push_back(pass);
        return passID;
    }


    void RenderGraph::SetFinalRenderPass(RenderPassID renderPassID)
    {
        m_OutputRenderPassID = renderPassID;
        ASSERT(renderPassID != NullRenderPassID, "Attempting to set final render pass ID to null render pass!")
    }


    void RenderGraph::SetOutputAttachment(ResourceID resourceID, UVec2 outputAttachmentDimensions)
    {
        m_OutputResourceID = resourceID;
        ASSERT(resourceID != NullResourceID, "Attempting to set output attachment ID to null resource ID!")
        m_OutputAttachmentDimensions = outputAttachmentDimensions;
    }


    void RenderGraph::EndBuildingRenderGraph()
    {
        PROFILE_SCOPE("RenderGraph::EndBuildingRenderGraph")

        BuildRenderGraph();
        SolveRenderPassExecutionOrder();
        CompileResourceStates();
        BuildRenderPassObjects();
        BuildRenderGraphResources();
    }


    const std::vector<CommandBufferHandle>& RenderGraph::Execute(SharedFrameContext& sharedFrameContext,
                                                                 uint32 swapchainImageIndex,
                                                                 const TextureHandle& outputAttachmentTexture)
    {
        PROFILE_SCOPE("RenderGraph::Execute")

        UpdateRenderGraphResourcesHold();
        UpdateOutputAttachmentResourceReferences(outputAttachmentTexture, swapchainImageIndex);

        std::vector<std::future<void>> renderPassFutures = {};
        m_RenderPassCommandBuffers[swapchainImageIndex].clear();
        m_RenderPassCommandBuffers[swapchainImageIndex].resize(m_ExecutionOrder.size(), nullptr);


        for (size_t i = 0; i < m_ExecutionOrder.size(); i++)
        {
            ThreadPool& threadPool = Engine::Get().GetJobManager().GetThreadPool();

            std::future<void> renderPassFuture = threadPool.SubmitTask(
                [this, i, swapchainImageIndex, &sharedFrameContext]()
                {
                    CommandBufferHandle renderPassCommandBuffer = RendererAPI::GetDevice().AllocateCommandBuffer();
                    renderPassCommandBuffer->BeginRecording();

                    PassIndex renderPassIndex = m_ExecutionOrder[i];
                    const RenderGraphPass& pass = m_Passes[renderPassIndex];
                    RenderPassHandle rhiRenderPass = m_RenderPasses[renderPassIndex];
                    RenderPassResources& renderPassResource = m_RenderPassResources[renderPassIndex][swapchainImageIndex];
                    m_RenderPassCommandBuffers[swapchainImageIndex][i] = renderPassCommandBuffer;

                    RenderGraphPassExecutionContext executionContext = {};
                    executionContext.RenderPass = rhiRenderPass;
                    executionContext.ReadAttachments = renderPassResource.DescriptorSet;
                    executionContext.ViewportSize = m_OutputAttachmentDimensions;
                    executionContext.CommandBuffer = renderPassCommandBuffer;

                    if (i == 0)
                    {
                        renderPassCommandBuffer->BeginLabel(m_DebugName, Vec4(1.0 , 1.0, 0, 1.0));
                    }

                    renderPassCommandBuffer->BeginLabel(pass.GetName(), Vec4(1.0 , 0.0, 1.0, 1.0));


                    // Barriers
                    SynchronizeResources(renderPassCommandBuffer, pass, swapchainImageIndex);

                    renderPassCommandBuffer->BeginRenderPass(rhiRenderPass, renderPassResource.RenderPassAttachmentResources);

                    pass.Execute(executionContext, sharedFrameContext);

                    renderPassCommandBuffer->EndRenderPass();


                    renderPassCommandBuffer->EndLabel();

                    if (i == m_ExecutionOrder.size() - 1)
                    {
                        renderPassCommandBuffer->EndLabel();
                    }

                    renderPassCommandBuffer->EndRecording();
                },
                0.8
            );

            renderPassFutures.emplace_back(std::move(renderPassFuture));
        }

        for (std::future<void>& renderPassCommandBufferFuture : renderPassFutures)
        {
            renderPassCommandBufferFuture.wait();
        }

        return m_RenderPassCommandBuffers[swapchainImageIndex];
    }


    void RenderGraph::ResizeResources(UVec2 outputAttachmentDimensions)
    {
        PROFILE_SCOPE("RenderGraph::ResizeResources")

        m_OutputAttachmentDimensions = outputAttachmentDimensions;

        AddRenderGraphResourcesToHold();

        m_RenderPassResources.clear();
        m_AttachmentTextures.clear();
        m_StorageTextures.clear();
        m_Buffers.clear();

        BuildRenderGraphResources();
    }


    void RenderGraph::ClearResourceHold()
    {
        m_RenderPassesHold.clear();
        m_AttachmentTexturesHold.clear();
        m_StorageTexturesHold.clear();
        m_BuffersHold.clear();
        m_FramesTillClear.clear();
    }


    void RenderGraph::BuildRenderGraph()
    {
        PROFILE_SCOPE("RenderGraph::BuildRenderGraph")

        // Add all the render passes as a node in the render graph
        for (size_t renderPassIndex = 0; renderPassIndex < m_Passes.size(); renderPassIndex++)
        {
            DirectedGraph<PassIndex>::Vertex renderPassNode = m_RenderGraph.AddVertex(renderPassIndex);
            m_RenderPassNodes.push_back(renderPassNode);
        }

        // Add edges to all render passes with dependencies
        for (size_t i = 0; i < m_Passes.size(); i++)
        {
            const RenderGraphPass& consumingPass = m_Passes[i];

            for (RenderPassID dependencyPass : consumingPass.GetExplicitDependencies())
            {
                DirectedGraph<PassIndex>::Vertex& earlierPassNode = m_RenderPassNodes[dependencyPass];
                DirectedGraph<PassIndex>::Vertex& dependentPassNode = m_RenderPassNodes[i];
                dependentPassNode.AddEdge(earlierPassNode, dependencyPass); // User node depends on origin node
            }
        }
    }


    void RenderGraph::SolveRenderPassExecutionOrder()
    {
        PROFILE_SCOPE("RenderGraph::SolveRenderPassExecutionOrder")

        // NOTE: For this render graph, number of out degrees equals number of dependencies

        // First a DFS to find all the nodes with 0 out degrees
        std::stack<DirectedGraph<PassIndex>::Vertex> nodesToVisit;
        std::unordered_set<DirectedGraph<PassIndex>::Vertex> visitedNodes;

        std::unordered_map<DirectedGraph<PassIndex>::Vertex, uint32> outDegreesOfNodes;
        std::unordered_map<DirectedGraph<PassIndex>::Vertex, std::vector<DirectedGraph<PassIndex>::Vertex>> directDependentsOfNode;
        std::queue<DirectedGraph<PassIndex>::Vertex> nodesWithZeroOutDegrees;

        ASSERT(m_OutputRenderPassID != NullRenderPassID, "Final render pass is not set in render graph!")

        DirectedGraph<PassIndex>::Vertex outputNode = m_RenderPassNodes[m_OutputRenderPassID];
        nodesToVisit.push(outputNode);

        while (!nodesToVisit.empty())
        {
            DirectedGraph<PassIndex>::Vertex currentNode = nodesToVisit.top();
            nodesToVisit.pop();

            if (visitedNodes.contains(currentNode)) { continue; }
            visitedNodes.insert(currentNode);

            // Push all nodes that share an edge with the current node and count the out degrees
            uint32 outDegrees = 0;
            for (DirectedGraph<PassIndex>::Edge edge : currentNode)
            {
                DirectedGraph<PassIndex>::Vertex dependencyPassNode = edge.GetRightVertex();
                nodesToVisit.push(dependencyPassNode);
                outDegrees++;

                directDependentsOfNode[dependencyPassNode].push_back(currentNode);
            }
            if (outDegrees == 0) { nodesWithZeroOutDegrees.push(currentNode); }
            outDegreesOfNodes[currentNode] = outDegrees;
        }



        // Kahn's Algorithm for the Topological Sort

        while (!nodesWithZeroOutDegrees.empty())
        {
            DirectedGraph<PassIndex>::Vertex currentNode = nodesWithZeroOutDegrees.front();
            nodesWithZeroOutDegrees.pop();

            m_ExecutionOrder.push_back(currentNode.GetData());

            // Decrement the out degrees for in degrees of the current node
            for (DirectedGraph<PassIndex>::Vertex& dependentNode : directDependentsOfNode[currentNode])
            {
                outDegreesOfNodes[dependentNode]--;
                if (outDegreesOfNodes[dependentNode] <= 0) { nodesWithZeroOutDegrees.push(dependentNode); }
            }
        }

        ASSERT(m_ExecutionOrder.size() == visitedNodes.size(), "Cycle detected in render graph!")
    }


    void RenderGraph::CompileResourceStates()
    {
        PROFILE_SCOPE("RenderGraph::CompileResourceStates")

        // Find all resources used throughout render graph
        for (PassIndex passIndex : m_ExecutionOrder)
        {
            const RenderGraphPass& pass = m_Passes[passIndex];

            for (ResourceID resourceID : pass.GetResourceAccesses())
            {
                m_AllResourcesUsed.insert(resourceID);
            }
        }

        // Update state tracking max sizes based on number of render passes and resources that can exist
        m_ResourceStatesByRenderPass.resize(m_Passes.size());
        for (int i = 0; i < m_ResourceStatesByRenderPass.size(); i++)
        {
            m_ResourceStatesByRenderPass[i].resize(m_ResourceMappings.size());
        }

        std::vector<ResourceState> currentStates = {};
        currentStates.resize(m_ResourceMappings.size());

        // Map current and previous resource accesses
        for (PassIndex passIndex : m_ExecutionOrder)
        {
            const RenderGraphPass& pass = m_Passes[passIndex];

            // Mapping previous access types for every resource
            for (int i = 0; i < m_ResourceMappings.size(); i++)
            {
                m_ResourceStatesByRenderPass[passIndex][i].PreviousAccess = currentStates[i].PreviousAccess;
            }

            // Finding the first and final access render pass for each resource
            for (ResourceID resourceID : pass.GetResourceAccesses())
            {
                // Finding first access render pass
                if (currentStates[resourceID].FirstAccessRenderPass == NullRenderPassID)
                {
                    currentStates[resourceID].FirstAccessRenderPass = passIndex;
                }

                // Finding final access render pass
                currentStates[resourceID].FinalAccessRenderPass = passIndex;
            }

            // Mapping current access types and updating currentState's .PreviousAccess to use for next pass
            for (ResourceID resourceID : pass.GetStandardTextureReads())
            {
                m_ResourceStatesByRenderPass[passIndex][resourceID].CurrentAccess = AccessType::READ;
                currentStates[resourceID].PreviousAccess = AccessType::READ; // Update current state for next pass's last known accesses
            }
            for (ResourceID resourceID : pass.GetStorageTextureReads())
            {
                m_ResourceStatesByRenderPass[passIndex][resourceID].CurrentAccess = AccessType::READ;
                currentStates[resourceID].PreviousAccess = AccessType::READ; // Update current state for next pass's last known accesses
            }
            for (ResourceID resourceID : pass.GetStorageBufferReads())
            {
                m_ResourceStatesByRenderPass[passIndex][resourceID].CurrentAccess = AccessType::READ;
                currentStates[resourceID].PreviousAccess = AccessType::READ; // Update current state for next pass's last known accesses
            }
            for (ResourceID resourceID : pass.GetUniformBufferReads())
            {
                m_ResourceStatesByRenderPass[passIndex][resourceID].CurrentAccess = AccessType::READ;
                currentStates[resourceID].PreviousAccess = AccessType::READ; // Update current state for next pass's last known accesses
            }

            for (ResourceID resourceID : pass.GetStandardTextureWrites())
            {
                m_ResourceStatesByRenderPass[passIndex][resourceID].CurrentAccess = AccessType::WRITE;
                currentStates[resourceID].PreviousAccess = AccessType::WRITE; // Update current state for next pass's last known accesses
            }
            for (ResourceID resourceID : pass.GetStorageTextureWrites())
            {
                m_ResourceStatesByRenderPass[passIndex][resourceID].CurrentAccess = AccessType::WRITE;
                currentStates[resourceID].PreviousAccess = AccessType::WRITE; // Update current state for next pass's last known accesses
            }
            for (ResourceID resourceID : pass.GetStorageBufferWrites())
            {
                m_ResourceStatesByRenderPass[passIndex][resourceID].CurrentAccess = AccessType::WRITE;
                currentStates[resourceID].PreviousAccess = AccessType::WRITE; // Update current state for next pass's last known accesses
            }
            for (ResourceID resourceID : pass.GetUniformBufferWrites())
            {
                m_ResourceStatesByRenderPass[passIndex][resourceID].CurrentAccess = AccessType::WRITE;
                currentStates[resourceID].PreviousAccess = AccessType::WRITE; // Update current state for next pass's last known accesses
            }
        }

        // Propagate first and final access render pass for each resource
        for (PassIndex passIndex : m_ExecutionOrder)
        {
            for (int i = 0; i < m_ResourceMappings.size(); i++)
            {
                m_ResourceStatesByRenderPass[passIndex][i].FirstAccessRenderPass = currentStates[i].FirstAccessRenderPass;
                m_ResourceStatesByRenderPass[passIndex][i].FinalAccessRenderPass = currentStates[i].FinalAccessRenderPass;
            }
        }
    }


    void RenderGraph::SynchronizeResources(CommandBufferHandle commandBuffer, const RenderGraphPass& pass, uint32 swapchainImageIndex)
    {
        PipelineBarrier pipelineBarrier = {};
        // pipelineBarrier.SourceStageMask = PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        // pipelineBarrier.DestinationStageMask = PIPELINE_STAGE_VERTEX_SHADER_BIT | PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
        pipelineBarrier.DependencyFlags = DependencyFlags::BY_REGION_BIT;


        PassIndex passIndex = GetRenderPassIndex(pass);
        ASSERT(passIndex != NullRenderPassIndex, "Render pass does not exist in render graph!")


        for (ResourceID resourceID : pass.GetResourceAccesses())
        {
            const ResourceState& resourceState = m_ResourceStatesByRenderPass[passIndex][resourceID];

            ASSERT(resourceState.CurrentAccess != AccessType::NONE, "Render pass states a resource access occurs but dependency tracking states no access occurs!")
            if (resourceState.CurrentAccess == resourceState.PreviousAccess && resourceState.CurrentAccess == AccessType::READ) { continue; }

            const ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];

            AccessFlags sourceAccess = 0;
            AccessFlags destinationAccess = 0;

            switch (resourceState.PreviousAccess)
            {
                case AccessType::READ:
                    sourceAccess |= ACCESS_FLAGS_SHADER_READ_BIT;
                    pipelineBarrier.SourceStageMask |= PIPELINE_STAGE_VERTEX_SHADER_BIT | PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                    break;
                case AccessType::WRITE:
                    sourceAccess |= ACCESS_FLAGS_COLOR_ATTACHMENT_WRITE_BIT | ACCESS_FLAGS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | ACCESS_FLAGS_MEMORY_WRITE_BIT;
                    pipelineBarrier.SourceStageMask |= PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
                    break;
                case AccessType::NONE:
                    pipelineBarrier.SourceStageMask |= PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT;
                    break;
            }

            switch (resourceState.CurrentAccess)
            {
                case AccessType::READ:
                    destinationAccess |= ACCESS_FLAGS_SHADER_READ_BIT;
                    pipelineBarrier.DestinationStageMask |= PIPELINE_STAGE_VERTEX_SHADER_BIT | PIPELINE_STAGE_FRAGMENT_SHADER_BIT;
                    break;
                case AccessType::WRITE:
                    destinationAccess |= ACCESS_FLAGS_COLOR_ATTACHMENT_WRITE_BIT | ACCESS_FLAGS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT | ACCESS_FLAGS_MEMORY_WRITE_BIT;
                    pipelineBarrier.DestinationStageMask |= PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT | PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
                    break;
                case AccessType::NONE:
                    break;
            }


            if (resourceMapping.ResourceType == ResourceType::STANDARD_TEXTURE)
            {
                const TextureHandle& texture = m_AttachmentTextures[resourceMapping.ResourceIndex][swapchainImageIndex];
                const LocalAttachment& attachmentDesc = m_AttachmentResourceDescriptions[resourceMapping.ResourceIndex];

                ImageLayout optimalLayout;

                if (resourceState.CurrentAccess == AccessType::READ)
                {
                    optimalLayout = ImageLayout::SHADER_READ_ONLY_OPTIMAL;
                }
                else
                {
                    // Write access

                    switch (attachmentDesc.AttachmentType)
                    {
                        case AttachmentType::COLOR:             optimalLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL; break;
                        case AttachmentType::DEPTH_STENCIL:     optimalLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL; break;
                        case AttachmentType::RESOLVE:           optimalLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL; break;
                    }
                }


                ImageLayout previousLayout;

                if (resourceState.PreviousAccess == AccessType::READ)
                {
                    previousLayout = ImageLayout::SHADER_READ_ONLY_OPTIMAL;
                }
                else if (resourceState.PreviousAccess == AccessType::WRITE)
                {
                    // Write access

                    switch (attachmentDesc.AttachmentType)
                    {
                        case AttachmentType::COLOR:             previousLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL; break;
                        case AttachmentType::DEPTH_STENCIL:     previousLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL; break;
                        case AttachmentType::RESOLVE:           previousLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL; break;
                    }
                }
                else
                {
                    // No Access
                    previousLayout = ImageLayout::UNDEFINED;
                }



                ImageMemoryBarrier imageMemoryBarrier = {};
                imageMemoryBarrier.SourceAccessMask = sourceAccess;
                imageMemoryBarrier.DestinationAccessMask = destinationAccess;
                imageMemoryBarrier.OldLayout = previousLayout;
                imageMemoryBarrier.NewLayout = optimalLayout;
                imageMemoryBarrier.SourceQueueFamilyIndex = QueueFamilyIgnored;
                imageMemoryBarrier.DestinationQueueFamilyIndex = QueueFamilyIgnored;
                imageMemoryBarrier.Image = texture;
                imageMemoryBarrier.ImageSubresourceRange = {
                    .AspectMask = texture->GetImageAspect(),
                    .BaseMipLevel = 0,
                    .LevelCount = texture->GetNumMipLevels(),
                    .BaseArrayLayer = 0,
                    .LayerCount = texture->GetNumLayers()
                };

                pipelineBarrier.ImageMemoryBarriers.push_back(imageMemoryBarrier);
            }
            else if (resourceMapping.ResourceType == ResourceType::STORAGE_TEXTURE)
            {
                const TextureHandle& texture = m_StorageTextures[resourceMapping.ResourceIndex][swapchainImageIndex];

                ImageMemoryBarrier imageMemoryBarrier = {};
                imageMemoryBarrier.SourceAccessMask = sourceAccess;
                imageMemoryBarrier.DestinationAccessMask = destinationAccess;
                imageMemoryBarrier.OldLayout = ImageLayout::GENERAL;
                imageMemoryBarrier.NewLayout = ImageLayout::GENERAL;
                imageMemoryBarrier.SourceQueueFamilyIndex = QueueFamilyIgnored;
                imageMemoryBarrier.DestinationQueueFamilyIndex = QueueFamilyIgnored;
                imageMemoryBarrier.Image = texture;
                imageMemoryBarrier.ImageSubresourceRange = {
                    .AspectMask = texture->GetImageAspect(),
                    .BaseMipLevel = 0,
                    .LevelCount = texture->GetNumMipLevels(),
                    .BaseArrayLayer = 0,
                    .LayerCount = texture->GetNumLayers()
                };

                pipelineBarrier.ImageMemoryBarriers.push_back(imageMemoryBarrier);
            }
            else if (resourceMapping.ResourceType == ResourceType::STORAGE_BUFFER && resourceMapping.ResourceType == ResourceType::UNIFORM_BUFFER)
            {
                const BufferHandle& buffer = m_Buffers[resourceMapping.ResourceIndex][swapchainImageIndex];

                BufferMemoryBarrier bufferMemoryBarrier = {};
                bufferMemoryBarrier.SourceAccessMask = sourceAccess;
                bufferMemoryBarrier.DestinationAccessMask = destinationAccess;
                bufferMemoryBarrier.SourceQueueFamilyIndex = QueueFamilyIgnored;
                bufferMemoryBarrier.DestinationQueueFamilyIndex = QueueFamilyIgnored;
                bufferMemoryBarrier.Buffer = buffer;
                bufferMemoryBarrier.Size = buffer->GetAllocatedSize();
                bufferMemoryBarrier.Offset = 0;

                pipelineBarrier.BufferMemoryBarriers.push_back(bufferMemoryBarrier);
            }
        }

        if (pipelineBarrier.BufferMemoryBarriers.size() == 0 &&
            pipelineBarrier.ImageMemoryBarriers.size() == 0 &&
            pipelineBarrier.MemoryBarriers.size() == 0)
        {
            return;
        }

        commandBuffer->SetPipelineBarrier(pipelineBarrier);
    }


    void RenderGraph::UpdateOutputAttachmentResourceReferences(const TextureHandle& outputAttachmentTexture, uint32 swapchainImageIndex)
    {
        m_AttachmentTextures[m_OutputResourceID][swapchainImageIndex] = outputAttachmentTexture;


        RenderGraphPass& outputAttachmentPass = m_Passes[m_OutputRenderPassID];
        RenderPassHandle& renderPassHandle = m_RenderPasses[m_OutputRenderPassID];
        RenderPassResources& outputAttachmentPassResources = m_RenderPassResources[m_OutputRenderPassID][swapchainImageIndex];

        // Update output attachment texture references



        int attachmentIndex = 0;
        for (ResourceID resourceID : outputAttachmentPass.GetResourceAccesses())
        {
            ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];
            ResourceState& resourceState = m_ResourceStatesByRenderPass[m_OutputRenderPassID][resourceID];
            if (resourceMapping.ResourceType != ResourceType::STANDARD_TEXTURE || resourceState.CurrentAccess != AccessType::WRITE) { continue; }

            if (resourceID == m_OutputResourceID)
            {
                outputAttachmentPassResources.RenderPassAttachmentResources[attachmentIndex].Resource = outputAttachmentTexture;

                LocalAttachment& localAttachment = m_AttachmentResourceDescriptions[resourceMapping.ResourceIndex];
                localAttachment.AttachmentDescription.InitialLayout = outputAttachmentTexture->GetLayout();
                localAttachment.InitialLayout = outputAttachmentTexture->GetLayout();
                localAttachment.AttachmentDescription.Format = outputAttachmentTexture->GetFormat();
                renderPassHandle->UpdateAttachmentDefinition(attachmentIndex, localAttachment.AttachmentDescription);
            }

            attachmentIndex++;
        }
    }


    void RenderGraph::BuildRenderPassObjects()
    {
        PROFILE_SCOPE("RenderGraph::BuildRenderPassObjects")

        // ----------------------------------------------------------------------------------------------------------------------------------
        // Pass One: Define the attachments for all the render passes ahead of building the render pass objects

        Device& device = RendererAPI::GetDevice();
        m_RenderPasses.resize(m_Passes.size(), nullptr);

        for (PassIndex renderPassIndex : m_ExecutionOrder)
        {
            RenderGraphPass& pass = m_Passes[renderPassIndex];
            RenderPassHandle& renderPass = m_RenderPasses[renderPassIndex];
            renderPass = device.CreateRenderPass();
            renderPass->BeginBuildingRenderPass();

            for (ResourceID resourceID : pass.GetResourceAccesses())
            {
                ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];
                ResourceState& resourceState = m_ResourceStatesByRenderPass[renderPassIndex][resourceID];
                if (resourceMapping.ResourceType != ResourceType::STANDARD_TEXTURE || resourceState.CurrentAccess != AccessType::WRITE) { continue; }
                LocalAttachment& localAttachment = m_AttachmentResourceDescriptions[resourceMapping.ResourceIndex];

                // Manage layout transitions
                localAttachment.AttachmentDescription.InitialLayout = localAttachment.LastKnownLayout;
                localAttachment.AttachmentDescription.FinalLayout = localAttachment.OptimalImageLayout;
                localAttachment.LastKnownLayout = localAttachment.AttachmentDescription.FinalLayout;


                if (m_ResourceStatesByRenderPass[renderPassIndex][resourceID].FirstAccessRenderPass != renderPassIndex)
                {
                    localAttachment.AttachmentDescription.LoadOp = AttachmentLoadOp::LOAD;

                    if (localAttachment.AttachmentType == AttachmentType::RESOLVE && resourceState.CurrentAccess == AccessType::WRITE)
                    {
                        localAttachment.AttachmentType = AttachmentType::COLOR; // Force color attachment when using writing
                    }
                }


                // Define attachments for use in the render pass object
                AttachmentIndex attachmentIndex = renderPass->DefineAttachment(localAttachment.AttachmentDescription);
            }

        }





        // ----------------------------------------------------------------------------------------------------------------------------------
        // Pass Two: Define the pass contents for all the render pass objects using the information compiled in Pass One


        for (PassIndex renderPassIndex : m_ExecutionOrder)
        {
            const RenderGraphPass& pass = m_Passes[renderPassIndex];
            RenderPassHandle& renderPass = m_RenderPasses[renderPassIndex];

            AE_LOG("Creating Render Pass: " << pass.GetName());

            int currentAttachmentIndex = 0;
            for (ResourceID resourceID : pass.GetResourceAccesses())
            {
                ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];
                ResourceState& resourceState = m_ResourceStatesByRenderPass[renderPassIndex][resourceID];
                if (resourceMapping.ResourceType != ResourceType::STANDARD_TEXTURE || resourceState.CurrentAccess != AccessType::WRITE) { continue; }

                LocalAttachment& localAttachment = m_AttachmentResourceDescriptions[resourceMapping.ResourceIndex];

                switch (localAttachment.AttachmentType)
                {
                    case AttachmentType::COLOR:
                        renderPass->AddColorAttachment(currentAttachmentIndex, localAttachment.OptimalImageLayout);
                        break;
                    case AttachmentType::DEPTH_STENCIL:
                        renderPass->AddDepthStencilAttachment(currentAttachmentIndex, localAttachment.OptimalImageLayout);
                        break;
                    case AttachmentType::RESOLVE:
                        renderPass->AddResolveAttachment(currentAttachmentIndex, localAttachment.OptimalImageLayout);
                        break;
                }

                currentAttachmentIndex++;
            }


            renderPass->EndBuildingRenderPass();
        }

        // ----------------------------------------------------------------------------------------------------------------------------------
    }


    void RenderGraph::BuildRenderGraphResources()
    {
        PROFILE_SCOPE("RenderGraph::BuildRenderPassResources")

        // ----------------------------------------------------------------------------------------------------------------------------------
        // Build the textures, render pass attachment resources, and descriptor sets for each render pass


        m_RenderPassResources.resize(m_Passes.size());

        m_AttachmentTextures.resize(m_AttachmentResourceDescriptions.size());
        m_StorageTextures.resize(m_StorageTextureResourceDescriptions.size());
        m_Buffers.resize(m_BufferResourceDescriptions.size());


        BuildRenderPassStorageTextures();
        BuildRenderPassBuffers();
        BuildRenderPassAttachmentTextures();


        for (PassIndex renderPassIndex : m_ExecutionOrder)
        {
            RenderPassHandle renderPass = m_RenderPasses[renderPassIndex];
            std::vector<RenderPassResources>& passResources = m_RenderPassResources[renderPassIndex];
            passResources.resize(m_MaxFramesInFlight);

            BuildRenderPassAttachmentResources(renderPassIndex);
            BuildRenderPassDescriptorSets(renderPassIndex);
        }

        m_ResourceBatchNumber++;
    }


    void RenderGraph::BuildRenderPassAttachmentTextures()
    {
        Device& device = RendererAPI::GetDevice();

        // --------------- Create texture RHI objects used as render pass attachments ------------------------

        for (ResourceID resourceID : m_AllResourcesUsed)
        {
            ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];
            if (resourceMapping.ResourceType != ResourceType::STANDARD_TEXTURE) { continue; }

            // --------------- Determine size of render pass write attachments ------------------------

            PassIndex firstAccessRenderPassIndex = m_ResourceStatesByRenderPass[m_OutputRenderPassID][resourceID].FirstAccessRenderPass; // Using m_OutputRenderPassID as it is guaranteed to exist and the .FirstAccessRenderPass is the same value for all render passes
            const RenderGraphPass& firstAccessPass = m_Passes[firstAccessRenderPassIndex];
            Vec3 passResourceDimensions = firstAccessPass.GetWriteAttachmentDimensions();

            if (passResourceDimensions == RenderGraph_OutputAttachmentDimensions)
            {
                passResourceDimensions /= -1;
                passResourceDimensions.x *= (float)m_OutputAttachmentDimensions.x;
                passResourceDimensions.y *= (float)m_OutputAttachmentDimensions.y;
                passResourceDimensions.z = 1;
            }
            else if (passResourceDimensions == RenderGraph_ViewportDimensions)
            {
                passResourceDimensions /= -1;
                UVec2 viewportDimensions = SceneRenderer::GetViewportSize();
                passResourceDimensions.x = (float)viewportDimensions.x;
                passResourceDimensions.y = (float)viewportDimensions.y;
                passResourceDimensions.z = 1;
            }
            else if (passResourceDimensions == RenderGraph_WindowFramebufferDimensions)
            {
                passResourceDimensions /= -1;
                UVec2 windowFramebufferDimensions = RendererAPI::GetContext().GetWindowFramebufferDimensions();
                passResourceDimensions.x = (float)windowFramebufferDimensions.x;
                passResourceDimensions.y = (float)windowFramebufferDimensions.y;
                passResourceDimensions.z = 1;
            }




            ResourceID attachmentIndex = m_ResourceMappings[resourceID].ResourceIndex;

            if (resourceID == m_OutputResourceID)
            {
                // Don't create texture for output resource (it will be passed into render graph later)
                for (size_t i = 0; i < m_MaxFramesInFlight; i++)
                {
                    TextureHandle attachmentTexture = std::shared_ptr<Texture>(nullptr);
                    m_AttachmentTextures[attachmentIndex].push_back(attachmentTexture);
                }
            }
            else
            {
                // Create texture for resource

                const LocalAttachment& localAttachment = m_AttachmentResourceDescriptions[attachmentIndex];

                TextureCreateInfo textureCreateInfo = {
                    .Format = localAttachment.AttachmentDescription.Format,
                    .Layout = localAttachment.InitialLayout,
                    .UsageFlags = localAttachment.AttachmentDescription.ImageUsageFlags,
                    .Dimensions = passResourceDimensions,
                    .ImageData = nullptr,
                    .LayerCount = localAttachment.AttachmentDescription.LayerCount,
                    .MipMapCount = localAttachment.AttachmentDescription.MipMapCount,
                    .MSAASampleCount = localAttachment.AttachmentDescription.MSAASamples
                };


                // Create the textures for the attachment

                for (size_t i = 0; i < m_MaxFramesInFlight; i++)
                {
                    TextureHandle attachmentTexture;
                    if (localAttachment.AttachmentDescription.TextureType == TextureType::IMAGE_2D)
                    {
                        attachmentTexture = device.CreateTexture(textureCreateInfo);
                    }
                    else if (localAttachment.AttachmentDescription.TextureType == TextureType::IMAGE_2D_ARRAY)
                    {
                        attachmentTexture = device.Create2DTextureArray(textureCreateInfo);
                    }
                    else if (localAttachment.AttachmentDescription.TextureType == TextureType::IMAGE_3D)
                    {
                        attachmentTexture = device.Create3DTexture(textureCreateInfo);
                    }
                    else if (localAttachment.AttachmentDescription.TextureType == TextureType::IMAGE_1D)
                    {
                        attachmentTexture = device.Create1DTexture(textureCreateInfo);
                    }
                    else if (localAttachment.AttachmentDescription.TextureType == TextureType::CUBEMAP)
                    {
                        attachmentTexture = device.CreateCubemap(textureCreateInfo);
                    }

                    m_AttachmentTextures[attachmentIndex].push_back(attachmentTexture);
                    RendererAPI::NameObject(attachmentTexture, std::string(localAttachment.Name) + "_" + std::to_string(i) + "_Batch_" + std::to_string(m_ResourceBatchNumber));
                }
            }
        }
    }


    void RenderGraph::BuildRenderPassStorageTextures()
    {
        Device& device = RendererAPI::GetDevice();

        for (ResourceID resourceID : m_AllResourcesUsed)
        {
            ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];
            if (resourceMapping.ResourceType != ResourceType::STORAGE_TEXTURE) { continue; }

            ResourceID storageTextureResourceIndex = m_ResourceMappings[resourceID].ResourceIndex;
            const StorageImageDescription& storageImageDesc = m_StorageTextureResourceDescriptions[storageTextureResourceIndex];

            // Define actual storage texture desc

            TextureCreateInfo textureCreateInfo = {
                .Format = storageImageDesc.Format,
                .Layout = ImageLayout::GENERAL,
                .UsageFlags = storageImageDesc.UsageFlags | IMAGE_USAGE_STORAGE_BIT,
                .Dimensions = storageImageDesc.Dimensions,
                .ImageData = nullptr,
                .LayerCount = storageImageDesc.LayerCount,
                .MipMapCount = storageImageDesc.MipMapCount,
                .MSAASampleCount = storageImageDesc.MSAASampleCount
            };


            for (size_t i = 0; i < m_MaxFramesInFlight; i++)
            {
                TextureHandle storageTexture;
                if (storageImageDesc.TextureType == TextureType::IMAGE_2D)
                {
                    storageTexture = device.CreateTexture(textureCreateInfo);
                }
                else if (storageImageDesc.TextureType == TextureType::IMAGE_2D_ARRAY)
                {
                    storageTexture = device.Create2DTextureArray(textureCreateInfo);
                }
                else if (storageImageDesc.TextureType == TextureType::IMAGE_3D)
                {
                    storageTexture = device.Create3DTexture(textureCreateInfo);
                }
                else if (storageImageDesc.TextureType == TextureType::IMAGE_1D)
                {
                    storageTexture = device.Create1DTexture(textureCreateInfo);
                }
                else if (storageImageDesc.TextureType == TextureType::CUBEMAP)
                {
                    storageTexture = device.CreateCubemap(textureCreateInfo);
                }

                 m_StorageTextures[storageTextureResourceIndex].push_back(storageTexture);
                RendererAPI::NameObject(storageTexture, std::string(storageImageDesc.Name) + "_" + std::to_string(i) + "_Batch_" + std::to_string(m_ResourceBatchNumber));
            }
        }
    }


    void RenderGraph::BuildRenderPassBuffers()
    {
        Device& device = RendererAPI::GetDevice();


        for (ResourceID resourceID : m_AllResourcesUsed)
        {
            ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];
            if (resourceMapping.ResourceType != ResourceType::STORAGE_TEXTURE) { continue; }

            ResourceID bufferResourceIndex = m_ResourceMappings[resourceID].ResourceIndex;
            const RenderPassBufferDescription& bufferDesc = m_BufferResourceDescriptions[bufferResourceIndex];


            for (size_t i = 0; i < m_MaxFramesInFlight; i++)
            {
                BufferHandle buffer;

                if (bufferDesc.BufferType == RenderGraphBufferType::STORAGE)
                {
                    buffer = device.CreateStorageBuffer(nullptr, bufferDesc.Length, bufferDesc.MemoryType);
                }
                else
                {
                    buffer = device.CreateUniformBuffer(nullptr, bufferDesc.Length, bufferDesc.MemoryType);
                }

                m_Buffers[bufferResourceIndex].push_back(buffer);
                RendererAPI::NameObject(buffer, std::string(bufferDesc.Name) + "_" + std::to_string(i) + "_Batch_" + std::to_string(m_ResourceBatchNumber));
            }
        }
    }


    void RenderGraph::BuildRenderPassAttachmentResources(PassIndex renderPassIndex)
    {
        RenderPassHandle renderPass = m_RenderPasses[renderPassIndex];
        const RenderGraphPass& pass = m_Passes[renderPassIndex];
        std::vector<RenderPassResources>& passResources = m_RenderPassResources[renderPassIndex];


        // Attachment Resources

        for (size_t i = 0; i < m_MaxFramesInFlight; i++)
        {
            // Initialize the attachment resources vector for the render pass
            passResources[i].RenderPassAttachmentResources = std::vector<AttachmentResource>();

            for (ResourceID resourceID : pass.GetResourceAccesses())
            {
                ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];
                ResourceState& resourceState = m_ResourceStatesByRenderPass[renderPassIndex][resourceID];
                if (resourceMapping.ResourceType != ResourceType::STANDARD_TEXTURE || resourceState.CurrentAccess != AccessType::WRITE) { continue; }

                const TextureHandle& attachmentTexture = m_AttachmentTextures[resourceMapping.ResourceIndex][i];

                AttachmentResource attachmentResource = {
                    .Resource = attachmentTexture,
                    .MipLevel = FullSubresourceRange,
                    .ArrayLayer = FullSubresourceRange
                };
                passResources[i].RenderPassAttachmentResources.push_back(attachmentResource);
            }
        }
    }


    void RenderGraph::BuildRenderPassDescriptorSets(PassIndex renderPassIndex)
    {
        Device& device = RendererAPI::GetDevice();
        RenderPassHandle renderPass = m_RenderPasses[renderPassIndex];
        const RenderGraphPass& pass = m_Passes[renderPassIndex];
        std::vector<RenderPassResources>& passResources = m_RenderPassResources[renderPassIndex];


        // Descriptor Sets

        for (size_t i = 0; i < m_MaxFramesInFlight; i++)
        {
            // Pull external attachment textures from the producer render pass' resources and add them to a descriptor set to read from
            passResources[i].DescriptorSet = device.CreateDescriptorSet();
            passResources[i].DescriptorSet->BeginBuildingSet();

            for (ResourceID resourceID : pass.GetResourceAccesses())
            {
                ResourceMapping& resourceMapping = m_ResourceMappings[resourceID];

                switch (resourceMapping.ResourceType)
                {
                    case ResourceType::STANDARD_TEXTURE:
                    {
                        if (m_ResourceStatesByRenderPass[renderPassIndex][resourceID].CurrentAccess == AccessType::WRITE) { continue; } // Framebuffer writes do not go in descriptor set

                        ResourceID attachmentTextureResourceIndex = resourceMapping.ResourceIndex;
                        const TextureHandle& attachmentTexture = m_AttachmentTextures[attachmentTextureResourceIndex][i];
                        passResources[i].DescriptorSet->AddDescriptorCombinedImageSampler(attachmentTexture, ShaderStage::ALL);
                        break;
                    }

                    case ResourceType::STORAGE_TEXTURE:
                    {
                        ResourceID storageTextureResourceIndex = resourceMapping.ResourceIndex;
                        const TextureHandle& storageTexture = m_StorageTextures[storageTextureResourceIndex][i];
                        passResources[i].DescriptorSet->AddDescriptorStorageImage(storageTexture, ShaderStage::ALL);
                        break;
                    }

                    case ResourceType::STORAGE_BUFFER:
                    {
                        ResourceID bufferResourceIndex = resourceMapping.ResourceIndex;
                        const BufferHandle& buffer = m_Buffers[bufferResourceIndex][i];
                        passResources[i].DescriptorSet->AddDescriptorStorageBuffer(buffer, ShaderStage::ALL);
                        break;
                    }
                    case ResourceType::UNIFORM_BUFFER:
                    {
                        ResourceID bufferResourceIndex = resourceMapping.ResourceIndex;
                        const BufferHandle& buffer = m_Buffers[bufferResourceIndex][i];
                        passResources[i].DescriptorSet->AddDescriptorUniformBuffer(buffer, ShaderStage::ALL);
                        break;
                    }

                }

            }

            passResources[i].DescriptorSet->EndBuildingSet();
            RendererAPI::NameObject(passResources[i].DescriptorSet, std::string(pass.GetName()) + "_ReadDescriptorSet_" + std::to_string(i) + "_Batch_" + std::to_string(m_ResourceBatchNumber));
        }
    }


    PassIndex RenderGraph::GetRenderPassIndex(const RenderGraphPass& pass)
    {
        for (int i = 0; i < m_Passes.size(); i++)
        {
            if (m_Passes[i].GetName() == pass.GetName()) { return i; }
        }

        return NullRenderPassIndex;
    }


    void RenderGraph::AddRenderGraphResourcesToHold()
    {
        PROFILE_SCOPE("RenderGraph::AddRenderGraphResourcesToHold")

        m_RenderPassesHold.push_back(m_RenderPasses);
        m_FramesTillClear.push_back(m_MaxFramesInFlight);
        m_RenderPassResourcesHold.push_back(m_RenderPassResources);

        m_AttachmentTexturesHold.push_back(m_AttachmentTextures);
        m_StorageTexturesHold.push_back(m_StorageTextures);
        m_BuffersHold.push_back(m_Buffers);
    }


    void RenderGraph::UpdateRenderGraphResourcesHold()
    {
        PROFILE_SCOPE("RenderGraph::UpdateRenderGraphResourcesHold")

        std::vector<uint32> indicesToRemove;

        // Queueing indices to remove because if it was removed immediately, resources would be
        // shifted and an index might be skipped and the loop would index out of bounds if a removal occured
        for (size_t i = 0; i < m_AttachmentTexturesHold.size(); i++)
        {
            uint32& framesTillClear = m_FramesTillClear[i];

            if (framesTillClear == 0)
            {
                indicesToRemove.push_back(i);
            }
            else
            {
                framesTillClear--;
            }
        }
        // Remove indices in reverse so that the indices remain correct
        for (uint32 indexToRemove : indicesToRemove | std::views::reverse)
        {
            // Remove the render graph resources from hold
            m_AttachmentTexturesHold.erase(m_AttachmentTexturesHold.begin() + indexToRemove);
            m_StorageTexturesHold.erase(m_StorageTexturesHold.begin() + indexToRemove);
            m_BuffersHold.erase(m_BuffersHold.begin() + indexToRemove);
            m_RenderPassResourcesHold.erase(m_RenderPassResourcesHold.begin() + indexToRemove);
            m_RenderPassesHold.erase(m_RenderPassesHold.begin() + indexToRemove);
            m_FramesTillClear.erase(m_FramesTillClear.begin() + indexToRemove);
        }
    }

}
