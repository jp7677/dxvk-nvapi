#pragma once

#include "../nvapi_private.h"

#define DXVK_NVAPI_ENUM_NAME(value) \
    case value:                     \
        return #value

namespace dxvk::log::fmt {
    template <typename Enum, std::string_view (*Name)(Enum)>
    struct EnumFormatter {
        constexpr auto parse(std::format_parse_context& ctx) { return ctx.begin(); }

        auto format(Enum value, std::format_context& ctx) const {
            return std::format_to(ctx.out(), "{}/{}", static_cast<std::underlying_type_t<Enum>>(value), Name(value));
        }
    };
}
