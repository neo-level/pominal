#include "socket.hpp"
#include <sys/socket.h>
#include <unistd.h>

namespace pominal::ipc {

auto socket_base::is_valid(const int socket) -> bool {
    return socket >= 0;
}

auto socket_base::close_socket(int& socket) -> void {
    if (!is_valid(socket)) {
        return;
    }
    close(socket);
    socket = -1;
}
}
