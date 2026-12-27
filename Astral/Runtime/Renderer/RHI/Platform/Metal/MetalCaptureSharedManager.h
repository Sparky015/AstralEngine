/**
* @file MetalCaptureSharedManager.h
* @author Andrew Fagan 
* @date 12/26/26
*/

#pragma once

namespace Astral {

    /**
     * @brief Manages capture calls to Metal capture layer
     * @note Requires launch from inside Xcode as well as MTL_CAPTURE_ENABLED=1 environment variable
     */
    class MetalCaptureSharedManager
    {
    public:
        MetalCaptureSharedManager() = default;
        ~MetalCaptureSharedManager() = default;

        /**
         * @brief Starts a Metal capture
         * @note Requires application launch from inside Xcode as well as MTL_CAPTURE_ENABLED=1 environment variable
         */
        void StartCapture();

        /**
         * @brief Ends Metal capture
         * @note Requires application launch from inside Xcode as well as MTL_CAPTURE_ENABLED=1 environment variable
         */
        void EndCapture();

    private:

        bool m_IsCaptureStarted = false;
    };

}