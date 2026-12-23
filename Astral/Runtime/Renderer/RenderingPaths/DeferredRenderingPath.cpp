/**
* @file DeferredRenderingPath.cpp
* @author Andrew Fagan
* @date 6/4/26
*/

#include "DeferredRenderingPath.h"

#include "Renderer/SceneRenderer.h"
#include "Renderer/RHI/RendererAPI.h"

namespace Astral {

    void DeferredRenderingPath::InitRenderPasses(uint32 numInFlightImages)
    {
        m_DeferredGeometryRenderPass.Init(numInFlightImages);
        m_CascadedShadowMapRenderPass.Init(numInFlightImages);
        m_DeferredLightingRenderPass.Init(numInFlightImages);
        m_EnvironmentMapRenderPass.Init(numInFlightImages);
        m_ToneMappingRenderPass.Init(numInFlightImages);
    }


    void DeferredRenderingPath::ShutdownRenderPasses()
    {
        m_ToneMappingRenderPass.Shutdown();
        m_EnvironmentMapRenderPass.Shutdown();
        m_DeferredLightingRenderPass.Shutdown();
        m_CascadedShadowMapRenderPass.Shutdown();
        m_DeferredGeometryRenderPass.Shutdown();
    }


    void DeferredRenderingPath::BuildRenderGraph(RenderGraph& outRenderGraph, UVec2 outputAttachmentDimensions)
    {
        const RendererSettings& rendererSettings = SceneRenderer::GetRendererSettings();
        uint32 maxFramesInFlight = RendererAPI::GetDevice().GetSwapchain().GetNumberOfImages();
        outRenderGraph.BeginBuildingRenderGraph(maxFramesInFlight, "World Rendering");


        AttachmentDescription albedoBufferDescription = {
            .Format = ImageFormat::R8G8B8A8_UNORM,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 0.0, 1.0)
        };

        AttachmentDescription metallicBufferDescription = {
            .Format = ImageFormat::R8_UNORM,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 0.0, 1.0)
        };

        AttachmentDescription roughnessBufferDescription = {
            .Format = ImageFormat::R8_UNORM,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 0.0, 1.0)
        };

        AttachmentDescription emissionBufferDescription = {
            .Format = ImageFormat::R8G8B8A8_UNORM,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 0.0, 1.0)
        };

        AttachmentDescription normalBufferDescription = {
            .Format = ImageFormat::R8G8B8A8_UNORM,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::COLOR_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 0.0, 1.0)
        };

        AttachmentDescription depthBufferDescription = {
            .Format = ImageFormat::D32_SFLOAT_S8_UINT,
            .ImageUsageFlags = IMAGE_USAGE_DEPTH_STENCIL_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
            .FinalLayout = ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
            .ClearColor = Vec4(1.0, 0.0, 0.0, 1.0)
        };

        ResourceID gBufferAlbedo = outRenderGraph.CreateColorAttachment(albedoBufferDescription, "GBuffer_Albedo", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);
        ResourceID gBufferMetallic = outRenderGraph.CreateColorAttachment(metallicBufferDescription, "GBuffer_Metallic", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);
        ResourceID gBufferRoughness = outRenderGraph.CreateColorAttachment(roughnessBufferDescription, "GBuffer_Roughness", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);
        ResourceID gBufferEmission = outRenderGraph.CreateColorAttachment(emissionBufferDescription, "GBuffer_Emission", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);
        ResourceID gBufferNormals = outRenderGraph.CreateColorAttachment(normalBufferDescription, "GBuffer_Normals", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);
        ResourceID gBufferDepth = outRenderGraph.CreateDepthStencilAttachment(depthBufferDescription, "GBuffer_Depth_Buffer", ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL);

        RenderGraphPass geometryPass = RenderGraphPass(
            RenderGraph_ViewportDimensions,
            "GBuffer Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
                m_DeferredGeometryRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
            });
        geometryPass.WriteStandardTexture(gBufferAlbedo);
        geometryPass.WriteStandardTexture(gBufferMetallic);
        geometryPass.WriteStandardTexture(gBufferRoughness);
        geometryPass.WriteStandardTexture(gBufferEmission);
        geometryPass.WriteStandardTexture(gBufferNormals);
        geometryPass.WriteStandardTexture(gBufferDepth);
        RenderPassID geometryPassID = outRenderGraph.AddPass(geometryPass);


        AttachmentDescription lightDepthBufferDescription = {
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
        ResourceID sunShadowMaps = outRenderGraph.CreateDepthStencilAttachment(lightDepthBufferDescription, "Light_Depth_Buffer", ImageLayout::DEPTH_STENCIL_ATTACHMENT_OPTIMAL);


        RenderGraphPass shadowMapPass = RenderGraphPass(
            Vec3(rendererSettings.ShadowMapResolution, rendererSettings.ShadowMapResolution, rendererSettings.NumShadowCascades),
            "Shadow Map Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
                m_CascadedShadowMapRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
            });
        shadowMapPass.WriteStandardTexture(sunShadowMaps);
        RenderPassID shadowMapPassID = outRenderGraph.AddPass(shadowMapPass);


        AttachmentDescription lightingTextureDescription = {
            .Format = ImageFormat::R16G16B16A16_SFLOAT,
            .ImageUsageFlags = IMAGE_USAGE_COLOR_ATTACHMENT_BIT,
            .LoadOp = AttachmentLoadOp::CLEAR,
            .StoreOp = AttachmentStoreOp::STORE,
            .InitialLayout = ImageLayout::SHADER_READ_ONLY_OPTIMAL,
            .FinalLayout = ImageLayout::SHADER_READ_ONLY_OPTIMAL,
            .ClearColor = Vec4(0.0, 0.0, 1.0, 1.0)
        };
        ResourceID lightingBuffer = outRenderGraph.CreateColorAttachment(lightingTextureDescription, "Deferred_Lighting_Buffer", ImageLayout::COLOR_ATTACHMENT_OPTIMAL);

        RenderGraphPass lightingPass = RenderGraphPass(
            RenderGraph_ViewportDimensions,
            "Lighting Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
            m_DeferredLightingRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
            });
        lightingPass.ReadStandardTexture(gBufferAlbedo);
        lightingPass.ReadStandardTexture(gBufferMetallic);
        lightingPass.ReadStandardTexture(gBufferRoughness);
        lightingPass.ReadStandardTexture(gBufferEmission);
        lightingPass.ReadStandardTexture(gBufferNormals);
        lightingPass.ReadStandardTexture(gBufferDepth);
        lightingPass.ReadStandardTexture(sunShadowMaps);

        lightingPass.WriteStandardTexture(lightingBuffer);
        lightingPass.AddDependency(shadowMapPassID);
        lightingPass.AddDependency(geometryPassID);
        RenderPassID lightingPassID = outRenderGraph.AddPass(lightingPass);


        RenderGraphPass environmentMapPass = RenderGraphPass(
            RenderGraph_ViewportDimensions,
            "Environment Map Pass",
            [&](RenderGraphPassExecutionContext& renderPassGraphExecutionContext, SharedFrameContext& sharedFrameContext) {
                m_EnvironmentMapRenderPass.Execute(renderPassGraphExecutionContext, sharedFrameContext);
            });
        environmentMapPass.WriteStandardTexture(lightingBuffer);
        environmentMapPass.WriteStandardTexture(gBufferDepth);
        environmentMapPass.AddDependency(lightingPassID);
        m_EnvironmentMapRenderPass.SetMSAASampleCount(SampleCount::SAMPLE_1_BIT);
        RenderPassID environmentMapPassID = outRenderGraph.AddPass(environmentMapPass);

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
        tonemappingPass.AddDependency(environmentMapPassID);
        RenderPassID tonemappingPassID = outRenderGraph.AddPass(tonemappingPass);



        switch (rendererSettings.DebugView)
        {
            case RendererDebugView::GBUFFER_ALBEDO: outRenderGraph.SetOutputAttachment(gBufferAlbedo, outputAttachmentDimensions); break;
            case RendererDebugView::GBUFFER_ROUGHNESS: outRenderGraph.SetOutputAttachment(gBufferRoughness, outputAttachmentDimensions); break;
            case RendererDebugView::GBUFFER_METALLIC: outRenderGraph.SetOutputAttachment(gBufferMetallic, outputAttachmentDimensions); break;
            case RendererDebugView::GBUFFER_EMISSION: outRenderGraph.SetOutputAttachment(gBufferEmission, outputAttachmentDimensions); break;
            case RendererDebugView::GBUFFER_NORMAL: outRenderGraph.SetOutputAttachment(gBufferNormals, outputAttachmentDimensions); break;
            case RendererDebugView::DEPTH: outRenderGraph.SetOutputAttachment(gBufferDepth, outputAttachmentDimensions); break;

            case RendererDebugView::NONE:
            default:
                outRenderGraph.SetFinalRenderPass(tonemappingPassID);
                outRenderGraph.SetOutputAttachment(tonemappedBuffer, outputAttachmentDimensions); break;
        }

        outRenderGraph.EndBuildingRenderGraph();
    }

}
