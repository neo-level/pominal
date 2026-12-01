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

public:
    argument_parser() = default;
    explicit argument_parser(std::span<std::string> args);
    explicit argument_parser(int argc, char* argv[]);
    [[nodiscard]] auto parse() const -> parsed_args;
    static auto print_help() -> void;
};

}
