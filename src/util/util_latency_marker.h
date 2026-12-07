#pragma once

#include "util_enum_format.h"

namespace dxvk {
    constexpr std::string_view latencyMarkerName(NV_LATENCY_MARKER_TYPE marker) {
        switch (marker) {
            DXVK_NVAPI_ENUM_NAME(SIMULATION_START);
            DXVK_NVAPI_ENUM_NAME(SIMULATION_END);
            DXVK_NVAPI_ENUM_NAME(RENDERSUBMIT_START);
            DXVK_NVAPI_ENUM_NAME(RENDERSUBMIT_END);
            DXVK_NVAPI_ENUM_NAME(PRESENT_START);
            DXVK_NVAPI_ENUM_NAME(PRESENT_END);
            DXVK_NVAPI_ENUM_NAME(INPUT_SAMPLE);
            DXVK_NVAPI_ENUM_NAME(TRIGGER_FLASH);
            DXVK_NVAPI_ENUM_NAME(PC_LATENCY_PING);
            DXVK_NVAPI_ENUM_NAME(OUT_OF_BAND_RENDERSUBMIT_START);
            DXVK_NVAPI_ENUM_NAME(OUT_OF_BAND_RENDERSUBMIT_END);
            DXVK_NVAPI_ENUM_NAME(OUT_OF_BAND_PRESENT_START);
            DXVK_NVAPI_ENUM_NAME(OUT_OF_BAND_PRESENT_END);
            default:
                return "UNKNOWN_TYPE";
        }
    }

    constexpr std::string_view latencyMarkerName(NV_VULKAN_LATENCY_MARKER_TYPE marker) {
        switch (marker) {
            DXVK_NVAPI_ENUM_NAME(VULKAN_SIMULATION_START);
            DXVK_NVAPI_ENUM_NAME(VULKAN_SIMULATION_END);
            DXVK_NVAPI_ENUM_NAME(VULKAN_RENDERSUBMIT_START);
            DXVK_NVAPI_ENUM_NAME(VULKAN_RENDERSUBMIT_END);
            DXVK_NVAPI_ENUM_NAME(VULKAN_PRESENT_START);
            DXVK_NVAPI_ENUM_NAME(VULKAN_PRESENT_END);
            DXVK_NVAPI_ENUM_NAME(VULKAN_INPUT_SAMPLE);
            DXVK_NVAPI_ENUM_NAME(VULKAN_TRIGGER_FLASH);
            DXVK_NVAPI_ENUM_NAME(VULKAN_PC_LATENCY_PING);
            DXVK_NVAPI_ENUM_NAME(VULKAN_OUT_OF_BAND_RENDERSUBMIT_START);
            DXVK_NVAPI_ENUM_NAME(VULKAN_OUT_OF_BAND_RENDERSUBMIT_END);
            DXVK_NVAPI_ENUM_NAME(VULKAN_OUT_OF_BAND_PRESENT_START);
            DXVK_NVAPI_ENUM_NAME(VULKAN_OUT_OF_BAND_PRESENT_END);
            default:
                return "UNKNOWN_TYPE";
        }
    }
}

template <>
struct std::formatter<NV_LATENCY_MARKER_TYPE> : dxvk::log::fmt::EnumFormatter<NV_LATENCY_MARKER_TYPE, dxvk::latencyMarkerName> {};

template <>
struct std::formatter<NV_VULKAN_LATENCY_MARKER_TYPE> : dxvk::log::fmt::EnumFormatter<NV_VULKAN_LATENCY_MARKER_TYPE, dxvk::latencyMarkerName> {};
