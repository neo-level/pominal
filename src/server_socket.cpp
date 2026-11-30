#include "server_socket.hpp"

#include <cstring>
#include <filesystem>
#include <sys/socket.h>
#include <sys/un.h>
namespace pominal::ipc {

server_socket::~server_socket() {
    if (is_valid(fd_)) {
        std::filesystem::remove(socket_path);
    }
}

auto server_socket::bind_and_listen() -> bool {
    std::filesystem::remove(socket_path);

    fd_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd_ < 0) {
        return false;
    }

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, socket_path, sizeof(addr.sun_path) - 1);

    if (bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        close_socket(fd_);
        return false;
    }

    if (listen(fd_, 5) < 0) {
        close_socket(fd_);
        return false;
    }

    return true;
}

auto server_socket::accept_connection() const -> int {
    return accept(fd_, nullptr, nullptr);
}

auto server_socket::send_response(const int client_fd, const std::string& data) -> bool {
    const auto bytes_sent{send(client_fd, data.c_str(), data.size(), 0)};
    return bytes_sent == static_cast<ssize_t>(data.size());
}

auto server_socket::receive_request(const int client_fd) -> std::optional<std::string> {
    char buffer[buffer_size];
    const auto bytes_received{recv(client_fd, buffer, buffer_size - 1, 0)};
    if (bytes_received <= 0) {
        return std::nullopt;
    }
    buffer[bytes_received] = '\0';
    return std::string{buffer};
}

}
