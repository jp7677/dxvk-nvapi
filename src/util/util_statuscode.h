#pragma once

#include "../nvapi_private.h"
#include "../inc/nvofapi/nvOpticalFlowCommon.h"
#include "util_string.h"
#include "util_log.h"

namespace dxvk {
    inline NvAPI_Status Ok() {
        return NVAPI_OK;
    }

    inline NvAPI_Status Ok(const std::string_view logMessage) {
        log::info("<-{}: OK", logMessage);
        return NVAPI_OK;
    }

    inline NvAPI_Status Ok(const std::string_view logMessage, bool& alreadyLogged) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            log::info("<-{}: OK", logMessage);

        return NVAPI_OK;
    }

    template <typename... Args>
    NvAPI_Status Ok(std::string_view name, std::format_string<Args...> format, Args&&... args) {
        if (log::enabled())
            log::info("<-{} ({}): OK", name, log::Message{format.get(), std::make_format_args(args...)});

        return NVAPI_OK;
    }

    template <typename... Args>
    NvAPI_Status Ok(std::string_view name, bool& alreadyLogged, std::format_string<Args...> format, Args&&... args) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            return Ok(name, format, std::forward<Args>(args)...);

        return NVAPI_OK;
    }

    inline NvAPI_Status Error() {
        return NVAPI_ERROR;
    }

    inline NvAPI_Status Error(const std::string_view logMessage) {
        log::info("<-{}: Error", logMessage);
        return NVAPI_ERROR;
    }

    template <typename... Args>
    NvAPI_Status Error(std::string_view name, std::format_string<Args...> format, Args&&... args) {
        if (log::enabled())
            log::info("<-{} ({}): Error", name, log::Message{format.get(), std::make_format_args(args...)});

        return NVAPI_ERROR;
    }

    inline NvAPI_Status Error(const std::string_view logMessage, VkResult vkResult) {
        log::info("<-{}: Error (vr: {})", logMessage, static_cast<int>(vkResult));
        return NVAPI_ERROR;
    }

    inline NvAPI_Status Error(const std::string_view logMessage, bool& alreadyLogged) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            log::info("<-{}: Error", logMessage);

        return NVAPI_ERROR;
    }

    inline NvAPI_Status NoImplementation() {
        return NVAPI_NO_IMPLEMENTATION;
    }

    inline NvAPI_Status NoImplementation(const std::string_view logMessage) {
        log::info("<-{}: No implementation", logMessage);
        return NVAPI_NO_IMPLEMENTATION;
    }

    template <typename... Args>
    NvAPI_Status NoImplementation(std::string_view name, std::format_string<Args...> format, Args&&... args) {
        if (log::enabled())
            log::info("<-{} ({}): No implementation", name, log::Message{format.get(), std::make_format_args(args...)});

        return NVAPI_NO_IMPLEMENTATION;
    }

    inline NvAPI_Status NoImplementation(const std::string_view logMessage, bool& alreadyLogged) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            log::info("<-{}: No implementation", logMessage);

        return NVAPI_NO_IMPLEMENTATION;
    }

    inline NvAPI_Status EndEnumeration(const std::string_view logMessage) {
        log::info("<-{}: End enumeration", logMessage);
        return NVAPI_END_ENUMERATION;
    }

    template <typename... Args>
    NvAPI_Status EndEnumeration(std::string_view name, std::format_string<Args...> format, Args&&... args) {
        if (log::enabled())
            log::info("<-{} ({}): End enumeration", name, log::Message{format.get(), std::make_format_args(args...)});

        return NVAPI_END_ENUMERATION;
    }

    inline NvAPI_Status ApiNotInitialized(const std::string_view logMessage) {
        log::info("<-{}: API not initialized", logMessage);
        return NVAPI_API_NOT_INTIALIZED;
    }

    inline NvAPI_Status InvalidPointer(const std::string_view logMessage) {
        log::info("<-{}: Invalid pointer", logMessage);
        return NVAPI_INVALID_POINTER;
    }

    inline NvAPI_Status InvalidArgument(const std::string_view logMessage) {
        log::info("<-{}: Invalid argument", logMessage);
        return NVAPI_INVALID_ARGUMENT;
    }

    template <typename... Args>
    NvAPI_Status InvalidArgument(std::string_view name, std::format_string<Args...> format, Args&&... args) {
        if (log::enabled())
            log::info("<-{} ({}): Invalid argument", name, log::Message{format.get(), std::make_format_args(args...)});

        return NVAPI_INVALID_ARGUMENT;
    }

    inline NvAPI_Status ExpectedPhysicalGpuHandle(const std::string_view logMessage) {
        log::info("<-{}: Expected physical GPU handle", logMessage);
        return NVAPI_EXPECTED_PHYSICAL_GPU_HANDLE;
    }

    inline NvAPI_Status ExpectedLogicalGpuHandle(const std::string_view logMessage) {
        log::info("<-{}: Expected logical GPU handle", logMessage);
        return NVAPI_EXPECTED_LOGICAL_GPU_HANDLE;
    }

    inline NvAPI_Status IncompatibleStructVersion(const std::string_view logMessage, NvU32 version) {
        log::info("<-{}: Incompatible struct version ({})", logMessage, version);
        return NVAPI_INCOMPATIBLE_STRUCT_VERSION;
    }

    inline NvAPI_Status HandleInvalidated(const std::string_view logMessage) {
        log::info("<-{}: Handle invalidated", logMessage);
        return NVAPI_HANDLE_INVALIDATED;
    }

    template <typename... Args>
    NvAPI_Status HandleInvalidated(std::string_view name, bool& alreadyLogged, std::format_string<Args...> format, Args&&... args) {
        if (log::enabled() && (log::tracing() || !std::exchange(alreadyLogged, true)))
            log::info("<-{} ({}): Handle invalidated", name, log::Message{format.get(), std::make_format_args(args...)});

        return NVAPI_HANDLE_INVALIDATED;
    }

    inline NvAPI_Status HandleInvalidated(const std::string_view logMessage, bool& alreadyLogged) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            log::info("<-{}: Handle invalidated", logMessage);

        return NVAPI_HANDLE_INVALIDATED;
    }

    inline NvAPI_Status ExpectedDisplayHandle(const std::string_view logMessage) {
        log::info("<-{}: Expected display handle", logMessage);
        return NVAPI_EXPECTED_DISPLAY_HANDLE;
    }

    inline NvAPI_Status NotSupported(const std::string_view logMessage) {
        log::info("<-{}: Not supported", logMessage);
        return NVAPI_NOT_SUPPORTED;
    }

    template <typename... Args>
    NvAPI_Status NotSupported(std::string_view name, std::format_string<Args...> format, Args&&... args) {
        if (log::enabled())
            log::info("<-{} ({}): Not supported", name, log::Message{format.get(), std::make_format_args(args...)});

        return NVAPI_NOT_SUPPORTED;
    }

    inline NvAPI_Status NotSupported(const std::string_view logMessage, bool& alreadyLogged) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            log::info("<-{}: Not supported", logMessage);

        return NVAPI_NOT_SUPPORTED;
    }

    inline NvAPI_Status DeviceBusy(const std::string_view logMessage, bool& alreadyLogged) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            log::info("<-{}: Device busy", logMessage);

        return NVAPI_DEVICE_BUSY;
    }

    inline NvAPI_Status InvalidDisplayId(const std::string_view logMessage) {
        log::info("<-{}: Invalid display ID", logMessage);
        return NVAPI_INVALID_DISPLAY_ID;
    }

    inline NvAPI_Status MosaicNotActive(const std::string_view logMessage) {
        log::info("<-{}: Mosaic not active", logMessage);
        return NVAPI_MOSAIC_NOT_ACTIVE;
    }

    inline NvAPI_Status NvidiaDeviceNotFound(const std::string_view logMessage) {
        log::info("<-{}: NVIDIA or other suitable device not found or initialization failed", logMessage);
        return NVAPI_NVIDIA_DEVICE_NOT_FOUND;
    }

    inline NvAPI_Status ProfileNotFound(const std::string_view logMessage) {
        log::info("<-{}: Profile not found", logMessage);
        return NVAPI_PROFILE_NOT_FOUND;
    }

    inline NvAPI_Status ExecutableNotFound(const std::string_view logMessage) {
        log::info("<-{}: Executable not found", logMessage);
        return NVAPI_EXECUTABLE_NOT_FOUND;
    }

    inline NvAPI_Status SettingNotFound(const std::string_view logMessage) {
        log::info("<-{}: Setting not found", logMessage);
        return NVAPI_SETTING_NOT_FOUND;
    }

    template <typename... Args>
    NvAPI_Status SettingNotFound(std::string_view name, std::format_string<Args...> format, Args&&... args) {
        if (log::enabled())
            log::info("<-{} ({}): Setting not found", name, log::Message{format.get(), std::make_format_args(args...)});

        return NVAPI_SETTING_NOT_FOUND;
    }

    inline NvAPI_Status InsufficientBuffer(const std::string_view logMessage) {
        log::info("<-{}: Insufficient Buffer", logMessage);
        return NVAPI_INSUFFICIENT_BUFFER;
    }

    inline NvAPI_Status NoActiveSliTopology(const std::string_view logMessage, bool& alreadyLogged) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            log::info("<-{}: No active SLI topology", logMessage);
        return NVAPI_NO_ACTIVE_SLI_TOPOLOGY;
    }

    inline NV_OF_STATUS Success(const std::string_view logMessage) {
        log::info("<-{}: Success", logMessage);
        return NV_OF_SUCCESS;
    }

    inline NV_OF_STATUS Success(const std::string_view logMessage, bool& alreadyLogged) {
        if (log::tracing() || !std::exchange(alreadyLogged, true))
            log::info("<-{}: Success", logMessage);

        return NV_OF_SUCCESS;
    }

    inline NV_OF_STATUS OFNotAvailable(const std::string_view logMessage) {
        log::info("<-{}: OpticalFlow Not Available", logMessage);
        return NV_OF_ERR_OF_NOT_AVAILABLE;
    }

    inline NV_OF_STATUS InvalidPtr(const std::string_view logMessage) {
        log::info("<-{}: Invalid Pointer", logMessage);
        return NV_OF_ERR_INVALID_PTR;
    }

    inline NV_OF_STATUS InvalidVersion(const std::string_view logMessage) {
        log::info("<-{}: Invalid Version", logMessage);
        return NV_OF_ERR_INVALID_VERSION;
    }

    inline NV_OF_STATUS ErrorGeneric(const std::string_view logMessage) {
        log::info("<-{}: Error", logMessage);
        return NV_OF_ERR_GENERIC;
    }
}
