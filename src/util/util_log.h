#pragma once

#include <format>

#include "../nvapi_private.h"
#include "util_log_format.h"
#include "util_string.h"

namespace dxvk::log {
    namespace fmt {
#if defined(_MSC_VER)
        constexpr auto hex_prefix = "0x";
#else
        constexpr auto hex_prefix = "";
#endif

        inline std::string hnd(const void* h) {
            if (!h)
                return "hnd=0x0";

            return str::format("hnd=", hex_prefix, std::hex, h);
        }

        inline std::ostream& operator<<(std::ostream& out, Pointer p) {
            if (!p.value)
                return out << "nullptr";

            return out << "ptr=" << hex_prefix << p.value;
        }

        inline std::string flt(const float f) {
            if (f == 0)
                return "0.0";

            if (f == 1)
                return "1.0";

            return str::format(f);
        }

        inline std::string hex(const uint32_t h) {
            if (h == 0)
                return "0x0";

            return str::format("0x", std::hex, h);
        }

        inline std::string flags(const uint32_t h) {
            if (h == 0)
                return "0x0";

            return str::format("flags=0x", std::setfill('0'), std::setw(4), std::hex, h);
        }

        inline std::string d3d12_cpu_descriptor_handle(D3D12_CPU_DESCRIPTOR_HANDLE h) {
            return str::format("{ptr=", hex_prefix, std::hex, h.ptr, "}");
        }

        inline std::string nv_latency_marker_params(NV_LATENCY_MARKER_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{version=", p->version, ",frameID=", p->frameID, ",markerType=", fromLatencyMarkerType(p->markerType), ",rsvd}");
        }

        inline std::string nv_async_frame_marker_params(NV_ASYNC_FRAME_MARKER_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{version=", p->version, ",frameID=", p->frameID, ",markerType=", fromLatencyMarkerType(p->markerType), ",presentFrameID=", p->presentFrameID, ",rsvd}");
        }

        inline std::string nvapi_d3d12_create_cubin_shader_params(NVAPI_D3D12_CREATE_CUBIN_SHADER_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{structSizeIn=", p->structSizeIn, ",pDevice=", Pointer{p->pDevice}, ",pCubin=", Pointer{p->pCubin}, ",size=", p->size, ",blockX=", p->blockX, ",blockY=", p->blockY, ",blockZ=", p->blockZ, ",dynSharedMemBytes=", p->dynSharedMemBytes, ",pShaderName=", p->pShaderName, ",flags=", p->flags, "}");
        }

        inline std::string nvapi_d3d12_get_cuda_merged_texture_sampler_object_params(NVAPI_D3D12_GET_CUDA_MERGED_TEXTURE_SAMPLER_OBJECT_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{structSizeIn=", p->structSizeIn, ",pDevice=", Pointer{p->pDevice}, ",texDesc=", d3d12_cpu_descriptor_handle(p->texDesc), ",smpDesc=", d3d12_cpu_descriptor_handle(p->smpDesc), "}");
        }

        inline std::string nvapi_d3d12_get_cuda_independent_descriptor_object_params(NVAPI_D3D12_GET_CUDA_INDEPENDENT_DESCRIPTOR_OBJECT_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{structSizeIn=", p->structSizeIn, ",pDevice=", Pointer{p->pDevice}, ",type=", p->type, ",desc=", d3d12_cpu_descriptor_handle(p->desc), "}");
        }

        inline std::string nv_vk_get_sleep_status_params(NV_VULKAN_GET_SLEEP_STATUS_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{version=", p->version, ",...,rsvd}");
        }

        inline std::string nv_vk_set_sleep_status_params(NV_VULKAN_SET_SLEEP_MODE_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{version=", p->version, ",bLowLatencyMode=", static_cast<bool>(p->bLowLatencyMode), ",bLowLatencyBoost=", static_cast<bool>(p->bLowLatencyBoost), ",minimumIntervalUs=", p->minimumIntervalUs, ",rsvd}");
        }

        inline std::string nv_vk_latency_result_params(NV_VULKAN_LATENCY_RESULT_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{version=", p->version, ",...,rsvd}");
        }

        inline std::string nv_vk_latency_marker_params(NV_VULKAN_LATENCY_MARKER_PARAMS* p) {
            if (!p)
                return "nullptr";

            return str::format("{version=", p->version, ",frameID=", p->frameID, ",markerType=", p->markerType, ",rsvd}");
        }

        inline std::string ngx_dlss_override_get_state_params(NV_NGX_DLSS_OVERRIDE_GET_STATE_PARAMS* p) {
            return str::format("{version=", p->version, ",processIdentifier=", p->processIdentifier, "}");
        }

        inline std::string ngx_dlss_override_set_state_params(NV_NGX_DLSS_OVERRIDE_SET_STATE_PARAMS* p) {
            return str::format("{version=", p->version, ",processIdentifier=", p->processIdentifier, ",feature=", p->feature, ",feedbackMask=0x", std::hex, p->feedbackMask, "}");
        }
    }

    enum Level : uint8_t {
        NONE,
        INFO,
        TRACE
    };

    struct Message {
        std::string_view format;
        std::format_args args;
    };
}

template <>
struct std::formatter<dxvk::log::Message> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(const dxvk::log::Message& message, std::format_context& ctx) const {
        return std::vformat_to(ctx.out(), message.format, message.args);
    }
};

namespace dxvk::log {
    bool enabled();
    bool tracing();

    void write(Level level, Message message);

    inline void info(std::string_view message) {
        if (enabled())
            write(INFO, {"{}", std::make_format_args(message)});
    }

    template <typename... Args>
        requires(sizeof...(Args) > 0)
    void info(std::format_string<Args...> format, Args&&... args) {
        if (enabled())
            write(INFO, {format.get(), std::make_format_args(args...)});
    }

    template <typename T>
    void append(std::stringstream& str, const T& arg) {
        str << arg;
    }

    template <typename T, typename... Tx>
    void append(std::stringstream& str, const T& arg, const Tx&... args) {
        str << arg << ", ";
        append(str, args...);
    }

    inline void trace(const std::string_view name) {
        if (tracing())
            write(TRACE, {"{}", std::make_format_args(name)});
    }

    template <typename... Args>
    void trace(std::string_view name, std::format_string<Args...> format, Args&&... args) {
        if (tracing()) {
            auto store = std::make_format_args(args...);
            Message detail{format.get(), store};
            write(TRACE, {"{} ({})", std::make_format_args(name, detail)});
        }
    }

    template <typename First, typename... Args>
        requires (!std::is_array_v<std::remove_reference_t<First>>)
    void trace(std::string_view name, First&& first, Args&&... args) {
        std::stringstream stream;
        append(stream, first, args...);
        trace(str::format(name, " (", stream.str(), ")"));
    }
}
