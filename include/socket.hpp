#pragma once

#include <optional>
#include <string>

namespace pominal::ipc {

inline constexpr auto socket_path{"/tmp/pominal.sock"};
inline constexpr std::size_t buffer_size{4096};

class socket_base {
public:
    socket_base() = default;
    virtual ~socket_base() = default;

    socket_base(const socket_base&) = delete;
    auto operator=(const socket_base&) -> socket_base& = delete;
    socket_base(socket_base&&) = delete;
    auto operator=(socket_base&&) -> socket_base& = delete;

    [[nodiscard]] static auto is_valid(int socket) -> bool;
    static auto close_socket(int& socket) -> void;
};

[[nodiscard]] auto is_server_running() -> bool;

}
