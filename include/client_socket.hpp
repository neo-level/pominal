#pragma once

#include "socket.hpp"

namespace pominal::ipc {

class client_socket final : public socket_base {
public:
    auto connect_to_server() -> bool;
    [[nodiscard]] auto send_request(const std::string& data) const -> bool;
    [[nodiscard]] auto receive_response() const -> std::optional<std::string>;

private:
    int fd_{-1};
};

}
