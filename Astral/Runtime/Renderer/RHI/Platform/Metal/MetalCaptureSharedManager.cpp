/**
* @file MetalCaptureSharedManager.cpp
* @author Andrew Fagan 
* @date 12/26/26
*/

#include "MetalCaptureSharedManager.h"

#include "Renderer/RHI/RendererAPI.h"

#include "Metal/Metal.hpp"

namespace Astral {

    void MetalCaptureSharedManager::StartCapture()
    {
        if (m_IsCaptureStarted)
        {
            AE_WARN("Metal Capture Manager: Failed to start capture (Previous capture was not ended)!")
        }

        Device& device = RendererAPI::GetDevice();
        MTL::Device* mtlDevice = (MTL::Device*)device.GetNativeHandle();

        MTL::CaptureDescriptor* captureDescriptor = MTL::CaptureDescriptor::alloc()->init();
        captureDescriptor->setCaptureObject(mtlDevice);

        MTL::CaptureManager* captureManager = MTL::CaptureManager::sharedCaptureManager();

        NS::Error* error = nullptr;
        captureManager->startCapture(captureDescriptor, &error);

        if (error)
        {
            AE_ERROR("Metal Capture Manager failed to start capture! Error: " << error->localizedDescription()->utf8String())
            error->release();
        }

        m_IsCaptureStarted = true;
    }


    void MetalCaptureSharedManager::EndCapture()
    {
        if (!m_IsCaptureStarted)
        {
            AE_WARN("Metal Capture Manager: Failed to end capture (A capture was not started)!")
        }

        MTL::CaptureManager* captureManager = MTL::CaptureManager::sharedCaptureManager();
        captureManager->stopCapture();

        m_IsCaptureStarted = false;
    }

}
