#include "parser.hpp"
#include <chrono>
#include <complex>
#include <iostream>

namespace pominal::cli {

argument_parser::argument_parser(const std::span<std::string> args) {
    for (auto i{1UZ}; i < args.size(); ++i) {
        args_.emplace_back(args[i]);
    }
}

argument_parser::argument_parser(const int argc, char* argv[]) {
    for (auto i{1}; i < argc; ++i) {
        args_.emplace_back(argv[i]);
    }
}

auto argument_parser::is_help(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool {
    if (arg == "-h" || arg == "--help") {
        result.show_help = true;
        return true;
    }
    return false;
}

auto argument_parser::daemon_mode(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool {
    if (arg == "-d" || arg == "--daemon") {
        result.daemon_mode = true;
        return true;
    }
    return false;
}

auto argument_parser::stop_daemon(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool {
    if (arg == "--stop-daemon") {
        result.stop_daemon = true;
        return true;
    }
    return false;
}
auto argument_parser::is_foreground(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool {
    if (arg == "--foreground") {
        result.foreground_mode = true;
        return true;
    }
    return false;
}

auto argument_parser::is_focus_time(const std::vector<std::string>::value_type& arg) -> bool {
    return arg == "-f" || arg == "--focus-time";
}

auto argument_parser::set_focus_duration(parsed_args& result, std::size_t& argument) const -> void {
    if (argument + 1 < args_.size()) {
        result.config.focus_duration = std::chrono::minutes{std::stoi(args_.at(++argument))};
    }
}

auto argument_parser::set_break_duration(parsed_args& result, std::size_t& argument) const -> void {
    if (argument + 1 < args_.size()) {
        result.config.short_break_duration = std::chrono::minutes{std::stoi(args_.at(++argument))};
    }
}

auto argument_parser::is_short_break(const std::vector<std::string>::value_type& arg) -> bool {
    return arg == "-s" || arg == "--short-break";
}

auto argument_parser::is_long_break(const std::vector<std::string>::value_type& arg) -> bool {
    return arg == "-l" || arg == "--long-break";
}

auto argument_parser::set_long_break_duration(parsed_args& result, std::size_t& argument) const -> void {
    if (argument + 1 < args_.size()) {
        result.config.long_break_duration = std::chrono::minutes{std::stoi(args_.at(++argument))};
    }
}

auto argument_parser::set_intervals(parsed_args& result, std::size_t& argument) const -> void {
    if (argument + 1 < args_.size()) {
        result.config.intervals_before_long_break = static_cast<std::uint8_t>(std::stoi(args_.at(++argument)));
    }
}

auto argument_parser::is_interval(const std::vector<std::string>::value_type& arg) -> bool {
    return arg == "-i" || arg == "--intervals";
}

auto argument_parser::validate_command(parsed_args& result, const std::vector<std::string>::value_type& arg) -> void {
    if (!result.command) {
        result.command = string_to_command(arg);
    } else {
        result.extra_args.push_back(arg);
    }
}
auto argument_parser::option_handled(parsed_args& result, const std::vector<std::string>::value_type& arg) -> bool {
    if (is_help(result, arg)) {
        return true;
    }

    if (daemon_mode(result, arg)) {
        return true;
    }

    if (stop_daemon(result, arg)) {
        return true;
    }

    if (is_foreground(result, arg)) {
        return true;
    }
    return false;
}

auto argument_parser::setting_handled(parsed_args& result, std::size_t argument,
                                      const std::vector<std::string>::value_type& arg) const -> bool {
    if (is_focus_time(arg)) {
        set_focus_duration(result, argument);
        return true;
    }

    if (is_short_break(arg)) {
        set_break_duration(result, argument);
        return true;
    }

    if (is_long_break(arg)) {
        set_long_break_duration(result, argument);
        return true;
    }

    if (is_interval(arg)) {
        set_intervals(result, argument);
        return true;
    }
    return false;
}

auto argument_parser::parse() const -> parsed_args {
    parsed_args result{};

    for (std::size_t i{0}; i < args_.size(); ++i) {
        const auto& arg{args_.at(i)};

        if (option_handled(result, arg)) {
            continue;
        }

        if (setting_handled(result, i, arg)) {
            continue;
        }

        validate_command(result, arg);
    }

    return result;
}

auto argument_parser::print_help() -> void {
    std::cout << R"(
pominal - A terminal-based Pomodoro timer service

USAGE:
    pominal [OPTIONS] [COMMAND]

COMMANDS:
    start           Start the timer (or resume if paused)
    pause           Pause the current timer
    stop            Stop and reset the timer
    reset           Reset current phase to beginning
    skip            Skip to next phase
    status          Show current timer status
    focus           Start a focus session
    short-break     Start a short break
    long-break      Start a long break
    interval <n>    Set current interval number

OPTIONS:
    -h, --help              Show this help message
    -d, --daemon            Start the background service
    --stop-daemon           Stop the background service
    --foreground            Run service in foreground (for debugging)
    -f, --focus-time <min>  Focus duration in minutes (default: 25)
    -s, --short-break <min> Short break duration in minutes (default: 5)
    -l, --long-break <min>  Long break duration in minutes (default: 15)
    -i, --intervals <n>     Intervals before long break (default: 4)

EXAMPLES:
    pominal -d                      Start the daemon
    pominal start                   Start the timer
    pominal status                  Check timer status
    pominal -f 30 -s 10 -d          Start daemon with custom times

)";
}

}
