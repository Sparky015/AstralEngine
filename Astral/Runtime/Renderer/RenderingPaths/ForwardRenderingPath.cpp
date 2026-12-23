/**
* @file ForwardRenderingPath.cpp
* @author Andrew Fagan
* @date 6/4/26
*/

#include "ForwardRenderingPath.h"

#include "Renderer/SceneRenderer.h"
#include "Renderer/RHI/RendererAPI.h"

namespace Astral {

    void ForwardRenderingPath::InitRenderPasses(uint32 numInFlightImages)
    {
        m_DepthRenderPass.Init(numInFlightImages);
        m_CascadedShadowMapRenderPass.Init(numInFlightImages);
        m_ForwardLightingRenderPass.Init(numInFlightImages);
        m_EnvironmentMapRenderPass.Init(numInFlightImages);
        m_ToneMappingRenderPass.Init(numInFlightImages);
    }


    void ForwardRenderingPath::ShutdownRenderPasses()
    {
        m_ToneMappingRenderPass.Shutdown();
        m_EnvironmentMapRenderPass.Shutdown();
        m_ForwardLightingRenderPass.Shutdown();
        m_CascadedShadowMapRenderPass.Shutdown();
        m_DepthRenderPass.Shutdown();
    }


    static constexpr SampleCount ForwardMSAASampleCount = SampleCount::SAMPLE_4_BIT;

    void ForwardRenderingPath::BuildRenderGraph(RenderGraph& outRenderGraph, UVec2 outputAttachmentDimensions)
    {
        const RendererSettings& rendererSettings = SceneRenderer::GetRendererSettings();
        uint32 maxFramesInFlight = RendererAPI::GetDevice().GetSwapchain().GetNumberOfImages();
        outRenderGraph.BeginBuildingRenderGraph(maxFramesInFlight, "World Rendering");


        AttachmentDescription depthMSAABufferDescription = {
            .Format = ImageFormat::D32_SFLOAT_S8_UINT,
            .ImageUsageFlags = IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(1.0, 0.0, 0.0, 1.0),
            .MSAASamples = ForwardMSAASampleCount
        };
        ResourceID MSAADepth = outRenderGraph.CreateDepthStencilAttachment(depthMSAABufferDescription, "Forward_Depth_MSAA_Buffer", ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL);

        RenderGraphPass depthPrePass = RenderGraphPass(
            RenderGraph_ViewportDimensions,
            "Depth Pre-Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
                m_DepthRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
            });

        depthPrePass.WriteStandardTexture(MSAADepth);
        RenderPassID depthPrePassID = outRenderGraph.AddPass(depthPrePass);


        AttachmentDescription shadowMapBufferDescription = {
            .Format = ImageFormat::D32_SFLOAT_S8_UINT,
            .ImageUsageFlags = IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(1.0, 0.0, 0.0, 1.0),
            .LayerCount = (uint32)rendererSettings.NumShadowCascades,
            .TextureType = TextureType::IMAGE_2D_ARRAY
        };
        ResourceID sunShadowMaps = outRenderGraph.CreateDepthStencilAttachment(shadowMapBufferDescription, "Shadow_Map_Buffer", ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL);

        RenderGraphPass shadowMapPass = RenderGraphPass(
            Vec3(rendererSettings.ShadowMapResolution, rendererSettings.ShadowMapResolution, rendererSettings.NumShadowCascades),
            "Shadow Map Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
                m_CascadedShadowMapRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
             });

        shadowMapPass.WriteStandardTexture(sunShadowMaps);
        RenderPassID shadowMapPassID = outRenderGraph.AddPass(shadowMapPass);


        AttachmentDescription lightingMSAATextureDescription = {
            .Format = ImageFormat::R16G16B16A16_SFLOAT,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::SHADER_READ_ONLY_OPTIMAL,
            .FinalLayout = ImageLayout::SHADER_READ_ONLY_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 0.0, 1.0),
            .MSAASamples = ForwardMSAASampleCount,
        };
        ResourceID MSAALightingBuffer = outRenderGraph.CreateColorAttachment(lightingMSAATextureDescription, "Forward_Lighting_MSAA_Buffer", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);

        RenderGraphPass lightingPass = RenderGraphPass(
            RenderGraph_ViewportDimensions,
            "Lighting Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
            m_ForwardLightingRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
            });

        lightingPass.ReadStandardTexture(sunShadowMaps);
        lightingPass.WriteStandardTexture(MSAALightingBuffer);
        lightingPass.WriteStandardTexture(MSAADepth);
        lightingPass.AddDependency(shadowMapPassID);
        lightingPass.AddDependency(depthPrePassID);
        RenderPassID lightingPassID = outRenderGraph.AddPass(lightingPass);

        AttachmentDescription lightingResolveTextureDescription = {
            .Format = ImageFormat::R16G16B16A16_SFLOAT,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::DONT_CARE,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::SHADER_READ_ONLY_OPTIMAL,
            .FinalLayout = ImageLayout::SHADER_READ_ONLY_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 0.0, 1.0),
        };

        ResourceID lightingBuffer = outRenderGraph.CreateResolveAttachment(lightingResolveTextureDescription, "Forward_Lighting_Buffer", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);

        RenderGraphPass environmentMapPass = RenderGraphPass(
            RenderGraph_ViewportDimensions,
            "Environment Map Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
                m_EnvironmentMapRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
            });

        environmentMapPass.WriteStandardTexture(MSAALightingBuffer);
        environmentMapPass.WriteStandardTexture(lightingBuffer);
        environmentMapPass.WriteStandardTexture(MSAADepth);
        environmentMapPass.AddDependency(lightingPassID);
        m_EnvironmentMapRenderPass.SetMSAASampleCount(SampleCount::SAMPLE_4_BIT);
        RenderPassID environmentPassID = outRenderGraph.AddPass(environmentMapPass);

        AttachmentDescription toneMappingOutputTextureDescription = {
            .Format = ImageFormat::R8G8B8A8_UNORM,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 1.0, 1.0)
        };
        ResourceID tonemappedBuffer = outRenderGraph.CreateColorAttachment(toneMappingOutputTextureDescription, "Tonemapping_Output_Buffer", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);

        RenderGraphPass tonemappingPass = RenderGraphPass(
            RenderGraph_ViewportDimensions,
            "Tonemapping Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
                m_ToneMappingRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
            });

        tonemappingPass.ReadStandardTexture(lightingBuffer);
        tonemappingPass.WriteStandardTexture(tonemappedBuffer);
        tonemappingPass.AddDependency(environmentPassID);
        RenderPassID tonemappingPassID = outRenderGraph.AddPass(tonemappingPass);


        outRenderGraph.SetOutputAttachment(tonemappedBuffer, outputAttachmentDimensions);
        outRenderGraph.SetFinalRenderPass(tonemappingPassID);
        outRenderGraph.EndBuildingRenderGraph();
    }

}
