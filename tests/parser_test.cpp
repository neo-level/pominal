#include "parser.hpp"
#include <gtest/gtest.h>
#include <array>

using namespace pominal;
using namespace pominal::cli;
using namespace std::chrono_literals;

TEST(parser, parse_help) {
    std::array<std::string, 2> args = {"pominal", "-h"};
    const auto parser{argument_parser(args)};
    auto result = parser.parse();
    EXPECT_EQ(result.show_help, true);

    args.at(1) = "--help";
    const auto parser1{argument_parser(args)};
    result = parser1.parse();
    EXPECT_EQ(result.show_help, true);
}

TEST(parser, parse_daemon) {
    std::array<std::string, 2> args = {"pominal", "-d"};
    const auto parser{argument_parser(args)};
    auto result = parser.parse();
    EXPECT_EQ(result.daemon_mode, true);

    args.at(1) = "--daemon";
    const auto parser1{argument_parser(args)};
    result = parser1.parse();
    EXPECT_EQ(result.daemon_mode, true);
}

TEST(parser, parse_daemon_stop) {
    std::array<std::string, 2> args = {"pominal", "--stop-daemon"};
    const auto parser{argument_parser(args)};
    auto const result = parser.parse();
    EXPECT_EQ(result.stop_daemon, true);
}

TEST(parser, parse_foreground) {
    std::array<std::string, 2> args = {"pominal", "--foreground"};
    const auto parser{argument_parser(args)};
    auto const result = parser.parse();
    EXPECT_EQ(result.foreground_mode, true);
}

TEST(parser, parse_focus_time) {
    std::array<std::string, 3> args = {"pominal", "-f", "30"};
    const auto parser{argument_parser(args)};
    auto result = parser.parse();
    EXPECT_EQ(result.config.focus_duration, 30min);

    args.at(1) = "--focus-time";
    args.at(2) = "35";
    const auto parser1{argument_parser(args)};
    result = parser1.parse();
    EXPECT_EQ(result.config.focus_duration, 35min);
}

TEST(parser, parse_short_break) {
    std::array<std::string, 3> args = {"pominal", "-s", "30"};
    const auto parser{argument_parser(args)};
    auto result = parser.parse();
    EXPECT_EQ(result.config.short_break_duration, 30min);

    args.at(1) = "--short-break";
    args.at(2) = "35";
    const auto parser1{argument_parser(args)};
    result = parser1.parse();
    EXPECT_EQ(result.config.short_break_duration, 35min);
}

TEST(parser, parse_long_break) {
    std::array<std::string, 3> args = {"pominal", "-l", "30"};
    const auto parser{argument_parser(args)};
    auto result = parser.parse();
    EXPECT_EQ(result.config.long_break_duration, 30min);

    args.at(1) = "--long-break";
    args.at(2) = "35";
    const auto parser1{argument_parser(args)};
    result = parser1.parse();
    EXPECT_EQ(result.config.long_break_duration, 35min);
}

TEST(parser, parse_intervals) {
    std::array<std::string, 3> args = {"pominal", "-i", "7"};
    const auto parser{argument_parser(args)};
    auto result = parser.parse();
    EXPECT_EQ(result.config.intervals_before_long_break, 7);

    args.at(1) = "--intervals";
    args.at(2) = "8";
    const auto parser1{argument_parser(args)};
    result = parser1.parse();
    EXPECT_EQ(result.config.intervals_before_long_break, 8);
}

TEST(parser, parse_commands) {
    std::array<std::string, 2> args = {"pominal", "start"};
    auto parser{argument_parser(args)};
    auto result{parser.parse()};
    EXPECT_EQ(result.command, command_type::start);

    args.at(1) = "pause";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::pause);

    args.at(1) = "stop";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::stop);

    args.at(1) = "reset";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::reset);

    args.at(1) = "skip";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::skip);

    args.at(1) = "status";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::status);

    args.at(1) = "focus";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::focus);

    args.at(1) = "short-break";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::short_break);

    args.at(1) = "long-break";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::long_break);

    args.at(1) = "interval";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::interval);

    args.at(1) = "shutdown";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::shutdown);

    args.at(1) = "";
    parser = argument_parser(args);
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::status);
}

TEST(parser, parse_commands_extra_args) {
    std::array<std::string, 3> args = {"pominal", "start", "hello"};
    auto const parser{argument_parser(args)};
    parsed_args result{};
    result.command = command_type::start;
    result = parser.parse();
    EXPECT_EQ(result.command, command_type::start);
    EXPECT_EQ(result.extra_args.front(), "hello");
}

TEST(parser, parse_cli_args) {
    char* argv[] = {"pominal", "start"};
    auto const parser{argument_parser(2, argv)};
    const auto result{parser.parse()};
    EXPECT_EQ(result.command, command_type::start);
}
