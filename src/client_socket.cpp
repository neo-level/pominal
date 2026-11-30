#include "client_socket.hpp"

#include <cstring>
#include <sys/socket.h>
#include <sys/un.h>

namespace pominal::ipc {

auto client_socket::connect_to_server() -> bool {
    fd_ = socket(AF_UNIX, SOCK_STREAM, 0);
    if (fd_ < 0) {
        return false;
    }

    sockaddr_un addr{};
    addr.sun_family = AF_UNIX;
    std::strncpy(addr.sun_path, socket_path, sizeof(addr.sun_path) - 1);

    if (connect(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        close_socket(fd_);
        return false;
    }

    return true;
}

auto client_socket::send_request(const std::string& data) const -> bool {
    const auto bytes_sent{send(fd_, data.c_str(), data.size(), 0)};
    return bytes_sent == static_cast<ssize_t>(data.size());
}

auto client_socket::receive_response() const -> std::optional<std::string> {
    char buffer[buffer_size];
    const auto bytes_received{recv(fd_, buffer, buffer_size - 1, 0)};
    if (bytes_received <= 0) {
        return std::nullopt;
    }
    buffer[bytes_received] = '\0';
    return std::string{buffer};
}

auto is_server_running() -> bool {
    client_socket client{};
    return client.connect_to_server();
}

}
