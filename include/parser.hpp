#pragma once

#include "types.hpp"
#include <optional>
#include <string>
#include <vector>

namespace pominal::cli {

struct parsed_args {
    std::optional<command_type> command{};
    timer_config config{};
    std::vector<std::string> extra_args{};
    bool show_help{false};
    bool daemon_mode{false};
    bool stop_daemon{false};
    bool foreground_mode{false};
};

class argument_parser {
    std::vector<std::string> args_;
    static auto is_help(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool;
    static auto daemon_mode(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool;
    static auto stop_daemon(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool;
    static auto is_foreground(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool;

    static auto is_focus_time(const std::vector<std::string>::value_type& arg) -> bool;
    auto set_focus_duration(parsed_args& result, std::size_t& argument) const -> void;

    static auto is_short_break(const std::vector<std::string>::value_type& arg) -> bool;
    auto set_break_duration(parsed_args& result, std::size_t& argument) const -> void;

    static auto is_long_break(const std::vector<std::string>::value_type& arg) -> bool;
    auto set_long_break_duration(parsed_args& result, std::size_t& argument) const -> void;

    static auto is_interval(const std::vector<std::string>::value_type& arg) -> bool;
    auto set_intervals(parsed_args& result, std::size_t& argument) const -> void;

    static auto option_handled(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool;
    auto setting_handled(parsed_args& result, std::size_t argument,
                         const std::vector<std::string>::value_type& arg) const -> bool;
    static auto validate_command(parsed_args& result, const std::vector<std::string>::value_type& arg) -> void;

public:
    argument_parser() = default;
    explicit argument_parser(std::span<std::string> args);
    explicit argument_parser(int argc, char* argv[]);
    [[nodiscard]] auto parse() const -> parsed_args;
    static auto print_help() -> void;
};

}
