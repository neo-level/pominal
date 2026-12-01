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
    result = parser.parse();
    EXPECT_EQ(result.show_help, true);
}

TEST(parser, parse_daemon) {
    std::array<std::string, 2> args = {"pominal", "-d"};
    const auto parser{argument_parser(args)};
    auto result = parser.parse();
    EXPECT_EQ(result.daemon_mode, true);

    args.at(1) = "--daemon";
    result = parser.parse();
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
