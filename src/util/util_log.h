#pragma once

#include <format>

#include "../nvapi_private.h"
#include "util_log_format.h"

namespace dxvk::log {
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
}
