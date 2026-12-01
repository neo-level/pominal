#include "parser.hpp"
#include <gtest/gtest.h>
#include <array>

using namespace pominal;
using namespace pominal::cli;
using namespace std::chrono_literals;

TEST(parser, parse_help) {
    std::array<char*, 2> args = {"pominal", "-h"};
    auto result = argument_parser::parse(2, args.data());
    EXPECT_EQ(result.show_help, true);

    args.at(1) = "--help";
    result = argument_parser::parse(2, args.data());
    EXPECT_EQ(result.show_help, true);
}

TEST(parser, parse_daemon) {
    std::array<char*, 2> args = {"pominal", "-d"};
    auto result = argument_parser::parse(2, args.data());
    EXPECT_EQ(result.daemon_mode, true);

    args.at(1) = "--daemon";
    result = argument_parser::parse(2, args.data());
    EXPECT_EQ(result.daemon_mode, true);
}

TEST(parser, parse_daemon_stop) {
    std::array<char*, 2> args = {"pominal", "--stop-daemon"};
    auto result = argument_parser::parse(2, args.data());
    EXPECT_EQ(result.stop_daemon, true);
}

TEST(parser, parse_foreground) {
    std::array<char*, 2> args = {"pominal", "--foreground"};
    auto result = argument_parser::parse(2, args.data());
    EXPECT_EQ(result.foreground_mode, true);
}

TEST(parser, parse_focus_time) {
    std::array<char*, 3> args = {"pominal", "-f", "30"};
    auto result = argument_parser::parse(3, args.data());
    EXPECT_EQ(result.config.focus_duration, 30min);

    args.at(1) = "--focus-time";
    args.at(2) = "35";
    result = argument_parser::parse(3, args.data());
    EXPECT_EQ(result.config.focus_duration, 35min);
}

TEST(parser, parse_short_break) {
    std::array<char*, 3> args = {"pominal", "-s", "30"};
    auto result = argument_parser::parse(3, args.data());
    EXPECT_EQ(result.config.short_break_duration, 30min);

    args.at(1) = "--short-break";
    args.at(2) = "35";
    result = argument_parser::parse(3, args.data());
    EXPECT_EQ(result.config.short_break_duration, 35min);
}

TEST(parser, parse_long_break) {
    std::array<char*, 3> args = {"pominal", "-l", "30"};
    auto result = argument_parser::parse(3, args.data());
    EXPECT_EQ(result.config.long_break_duration, 30min);

    args.at(1) = "--long-break";
    args.at(2) = "35";
    result = argument_parser::parse(3, args.data());
    EXPECT_EQ(result.config.long_break_duration, 35min);
}

TEST(parser, parse_intervals) {
    std::array<char*, 3> args = {"pominal", "-i", "7"};
    auto result = argument_parser::parse(3, args.data());
    EXPECT_EQ(result.config.intervals_before_long_break, 7);

    args.at(1) = "--intervals";
    args.at(2) = "8";
    result = argument_parser::parse(3, args.data());
    EXPECT_EQ(result.config.intervals_before_long_break, 8);
}
