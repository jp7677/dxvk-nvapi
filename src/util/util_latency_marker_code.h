#pragma once

#include "../nvapi_private.h"
#include <format>

namespace dxvk {
    inline std::string_view latencyMarkerName(const uint32_t type) {
        static const std::map<uint32_t, std::string_view> types{
            MAP_ENUM_VALUE(SIMULATION_START),
            MAP_ENUM_VALUE(SIMULATION_END),
            MAP_ENUM_VALUE(RENDERSUBMIT_START),
            MAP_ENUM_VALUE(RENDERSUBMIT_END),
            MAP_ENUM_VALUE(PRESENT_START),
            MAP_ENUM_VALUE(PRESENT_END),
            MAP_ENUM_VALUE(INPUT_SAMPLE),
            MAP_ENUM_VALUE(TRIGGER_FLASH),
            MAP_ENUM_VALUE(PC_LATENCY_PING),
            MAP_ENUM_VALUE(OUT_OF_BAND_RENDERSUBMIT_START),
            MAP_ENUM_VALUE(OUT_OF_BAND_RENDERSUBMIT_END),
            MAP_ENUM_VALUE(OUT_OF_BAND_PRESENT_START),
            MAP_ENUM_VALUE(OUT_OF_BAND_PRESENT_END),
        };

        auto it = types.find(type);
        return it != types.end() ? it->second : std::string_view{};
    }

    namespace log::fmt {
        struct LatencyMarker {
            uint32_t value;
        };
    }
}

template <>
struct std::formatter<dxvk::log::fmt::LatencyMarker> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(dxvk::log::fmt::LatencyMarker marker, std::format_context& ctx) const {
        if (auto name = dxvk::latencyMarkerName(marker.value); !name.empty())
            return std::format_to(ctx.out(), "{}", name);

        return std::format_to(ctx.out(), "UNKNOWN_TYPE/{}", marker.value);
    }
};
