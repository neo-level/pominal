#pragma once

#include "socket.hpp"

namespace pominal::ipc {

class server_socket final : public socket_base {
public:
    server_socket() = default;
    ~server_socket() override;
    server_socket(const server_socket& other) = delete;
    server_socket(server_socket&& other) noexcept = delete;
    auto operator=(const server_socket& other) -> server_socket& = delete;
    auto operator=(server_socket&& other) noexcept -> server_socket& = delete;

    auto bind_and_listen() -> bool;
    [[nodiscard]] auto accept_connection() const -> int;
    [[nodiscard]] static auto send_response(int client_fd, const std::string& data) -> bool;
    [[nodiscard]] static auto receive_request(int client_fd) -> std::optional<std::string>;

private:
    int fd_{-1};
};

}
