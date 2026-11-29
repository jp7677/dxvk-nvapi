#pragma once

#include <format>
#include "util_latency_marker_code.h"

namespace dxvk::log::fmt {
    struct Pointer {
        const void* value;
    };

    inline Pointer ptr(const void* value) {
        return {value};
    }

    struct Handle {
        const void* value;
    };

    struct Float {
        float value;
    };

    struct Flags {
        uint32_t value;
    };

    struct Descriptor {
        uintptr_t value;
    };

    template <typename T>
    struct Params {
        const T* value;
    };
}

template <>
struct std::formatter<dxvk::log::fmt::Pointer> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(dxvk::log::fmt::Pointer p, std::format_context& ctx) const {
        if (!p.value)
            return std::format_to(ctx.out(), "nullptr");

        return std::format_to(ctx.out(), "ptr={:p}", p.value);
    }
};

template <>
struct std::formatter<dxvk::log::fmt::Handle> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(dxvk::log::fmt::Handle p, std::format_context& ctx) const {
        if (!p.value)
            return std::format_to(ctx.out(), "hnd=0x0");

        return std::format_to(ctx.out(), "hnd={:p}", p.value);
    }
};

template <>
struct std::formatter<dxvk::log::fmt::Float> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(dxvk::log::fmt::Float p, std::format_context& ctx) const {
        if (p.value == 0 || p.value == 1)
            return std::format_to(ctx.out(), "{:.1f}", p.value == 0 ? 0.0f : 1.0f);

        return std::format_to(ctx.out(), "{:.6g}", p.value);
    }
};

template <>
struct std::formatter<dxvk::log::fmt::Flags> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(dxvk::log::fmt::Flags p, std::format_context& ctx) const {
        if (!p.value)
            return std::format_to(ctx.out(), "0x0");

        return std::format_to(ctx.out(), "flags=0x{:04x}", p.value);
    }
};

template <>
struct std::formatter<dxvk::log::fmt::Descriptor> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(dxvk::log::fmt::Descriptor p, std::format_context& ctx) const {
#if defined(_MSC_VER)
        return std::format_to(ctx.out(), "{{ptr=0x{:x}}}", p.value);
#else
        return std::format_to(ctx.out(), "{{ptr={:x}}}", p.value);
#endif
    }
};

namespace dxvk::log::fmt {
    inline auto formatParams(std::format_context& ctx, const NV_LATENCY_MARKER_PARAMS& p) {
        return std::format_to(ctx.out(), "{{version={},frameID={},markerType={},rsvd}}", p.version, p.frameID, fromLatencyMarkerType(p.markerType));
    }

    inline auto formatParams(std::format_context& ctx, const NV_ASYNC_FRAME_MARKER_PARAMS& p) {
        return std::format_to(ctx.out(), "{{version={},frameID={},markerType={},presentFrameID={},rsvd}}", p.version, p.frameID, fromLatencyMarkerType(p.markerType), p.presentFrameID);
    }

    inline auto formatParams(std::format_context& ctx, const NVAPI_D3D12_CREATE_CUBIN_SHADER_PARAMS& p) {
        return std::format_to(ctx.out(), "{{structSizeIn={},pDevice={},pCubin={},size={},blockX={},blockY={},blockZ={},dynSharedMemBytes={},pShaderName={},flags={}}}", p.structSizeIn, Pointer{p.pDevice}, Pointer{p.pCubin}, p.size, p.blockX, p.blockY, p.blockZ, p.dynSharedMemBytes, p.pShaderName ? p.pShaderName : "nullptr", p.flags);
    }

    inline auto formatParams(std::format_context& ctx, const NVAPI_D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS& p) {
        return std::format_to(ctx.out(), "{{structSizeIn={},pDevice={},texDesc={},smpDesc={}}}", p.structSizeIn, Pointer{p.pDevice}, Descriptor{p.texDesc.ptr}, Descriptor{p.smpDesc.ptr});
    }

    inline auto formatParams(std::format_context& ctx, const NVAPI_D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS& p) {
        return std::format_to(ctx.out(), "{{structSizeIn={},pDevice={},type={},desc={}}}", p.structSizeIn, Pointer{p.pDevice}, static_cast<int>(p.type), Descriptor{p.desc.ptr});
    }

    inline auto formatParams(std::format_context& ctx, const NV_VULKAN_GET_SLEEP_STATUS_PARAMS& p) {
        return std::format_to(ctx.out(), "{{version={},...,rsvd}}", p.version);
    }

    inline auto formatParams(std::format_context& ctx, const NV_VULKAN_SET_SLEEP_MODE_PARAMS& p) {
        return std::format_to(ctx.out(), "{{version={},bLowLatencyMode={},bLowLatencyBoost={},minimumIntervalUs={},rsvd}}", p.version, static_cast<unsigned>(p.bLowLatencyMode), static_cast<unsigned>(p.bLowLatencyBoost), p.minimumIntervalUs);
    }

    inline auto formatParams(std::format_context& ctx, const NV_VULKAN_LATENCY_RESULT_PARAMS& p) {
        return std::format_to(ctx.out(), "{{version={},...,rsvd}}", p.version);
    }

    inline auto formatParams(std::format_context& ctx, const NV_VULKAN_LATENCY_MARKER_PARAMS& p) {
        return std::format_to(ctx.out(), "{{version={},frameID={},markerType={},rsvd}}", p.version, p.frameID, static_cast<int>(p.markerType));
    }

    inline auto formatParams(std::format_context& ctx, const NV_NGX_DLSS_OVERRIDE_GET_STATE_PARAMS& p) {
        return std::format_to(ctx.out(), "{{version={},processIdentifier={}}}", p.version, p.processIdentifier);
    }

    inline auto formatParams(std::format_context& ctx, const NV_NGX_DLSS_OVERRIDE_SET_STATE_PARAMS& p) {
        return std::format_to(ctx.out(), "{{version={},processIdentifier={},feature={},feedbackMask=0x{:x}}}", p.version, p.processIdentifier, static_cast<int>(p.feature), p.feedbackMask);
    }

}

template <typename T>
struct std::formatter<dxvk::log::fmt::Params<T>> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(dxvk::log::fmt::Params<T> p, std::format_context& ctx) const {
        if (!p.value)
            return std::format_to(ctx.out(), "nullptr");

        return dxvk::log::fmt::formatParams(ctx, *p.value);
    }
};
