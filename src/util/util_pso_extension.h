#pragma once

#include "util_enum_format.h"

namespace dxvk {
    inline std::string_view fromPsoExtension(NV_PSO_EXTENSION code) {
        static const std::map<NV_PSO_EXTENSION, std::string_view> codes{
            MAP_ENUM_VALUE(NV_PSO_RASTER_EXTENSION),
            MAP_ENUM_VALUE(NV_PSO_REQUEST_FASTGS_EXTENSION),
            MAP_ENUM_VALUE(NV_PSO_GEOMETRY_SHADER_EXTENSION),
            MAP_ENUM_VALUE(NV_PSO_ENABLE_DEPTH_BOUND_TEST_EXTENSION),
            MAP_ENUM_VALUE(NV_PSO_EXPLICIT_FASTGS_EXTENSION),
            MAP_ENUM_VALUE(NV_PSO_SET_SHADER_EXTENSION_SLOT_AND_SPACE),
            MAP_ENUM_VALUE(NV_PSO_VERTEX_SHADER_EXTENSION),
            MAP_ENUM_VALUE(NV_PSO_DOMAIN_SHADER_EXTENSION),
            MAP_ENUM_VALUE(NV_PSO_HULL_SHADER_EXTENSION),
        };

        auto it = codes.find(code);
        return it != codes.end() ? it->second : "UNKNOWN_SHADER_EXTENSION";
    }
}

template <>
struct std::formatter<NV_PSO_EXTENSION> : dxvk::log::fmt::EnumFormatter<NV_PSO_EXTENSION, dxvk::fromPsoExtension> {};

namespace dxvk::log::fmt {
    struct PsoExtensions {
        std::span<const NVAPI_D3D12_PSO_EXTENSION_DESC* const> descriptors;
    };
}

template <>
struct std::formatter<dxvk::log::fmt::PsoExtensions> {
    constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

    auto format(dxvk::log::fmt::PsoExtensions extensions, std::format_context& ctx) const {
        auto out = ctx.out();
        std::string_view separator;
        for (auto* desc : extensions.descriptors) {
            out = std::format_to(out, "{}{}", separator, desc->psoExtension);
            separator = ",";
        }
        return out;
    }
};
