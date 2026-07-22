#include "net/socket.hpp"

#include <cerrno>
#include <string>

#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

namespace socketlab::net {

namespace {

sockaddr_in make_ipv4_address(std::uint16_t port) {
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(port);
    return address;
}

} // namespace

Socket::Socket(int native_handle)
    : native_handle_(native_handle) {}

Socket::~Socket() {
    if (is_open()) {
        ::close(native_handle_);
    }
}

Socket::Socket(Socket&& other) noexcept
    : native_handle_(other.native_handle_) {
    other.native_handle_ = -1;
}

Socket& Socket::operator=(Socket&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    if (is_open()) {
        ::close(native_handle_);
    }

    native_handle_ = other.native_handle_;
    other.native_handle_ = -1;
    return *this;
}

std::optional<Socket> Socket::create_tcp() {
    const int handle = ::socket(AF_INET, SOCK_STREAM, 0);
    if (handle == -1) {
        return std::nullopt;
    }

    return Socket(handle);
}

bool Socket::bind_to_port(std::uint16_t port) const {
    int reuse_address = 1;
    if (::setsockopt(native_handle_, SOL_SOCKET, SO_REUSEADDR,
                     &reuse_address, sizeof(reuse_address)) == -1) {
        return false;
    }

    const sockaddr_in address = make_ipv4_address(port);
    return ::bind(native_handle_, reinterpret_cast<const sockaddr*>(&address),
                  sizeof(address)) != -1;
}

bool Socket::listen_for_connections(int backlog) const {
    return ::listen(native_handle_, backlog) != -1;
}

std::optional<Socket> Socket::accept_connection() const {
    const int client_handle = ::accept(native_handle_, nullptr, nullptr);
    if (client_handle == -1) {
        return std::nullopt;
    }

    return Socket(client_handle);
}

bool Socket::connect_to(std::string_view host, std::uint16_t port) const {
    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;

    const std::string port_text = std::to_string(port);
    addrinfo* results = nullptr;
    const int result = ::getaddrinfo(std::string(host).c_str(), port_text.c_str(),
                                     &hints, &results);
    if (result != 0) {
        errno = ECONNREFUSED;
        return false;
    }

    const bool connected =
        ::connect(native_handle_, results->ai_addr, results->ai_addrlen) != -1;
    ::freeaddrinfo(results);
    return connected;
}

bool Socket::send_all(std::string_view message) const {
    std::size_t bytes_sent = 0;
    while (bytes_sent < message.size()) {
        const ssize_t result = ::send(native_handle_, message.data() + bytes_sent,
                                      message.size() - bytes_sent, 0);
        if (result <= 0) {
            return false;
        }
        bytes_sent += static_cast<std::size_t>(result);
    }
    return true;
}

std::optional<std::string> Socket::receive_some(std::size_t max_bytes) const {
    std::string message(max_bytes, '\0');
    const ssize_t bytes_received = ::recv(native_handle_, message.data(), max_bytes, 0);
    if (bytes_received == -1) {
        return std::nullopt;
    }

    message.resize(static_cast<std::size_t>(bytes_received));
    return message;
}

bool Socket::is_open() const noexcept {
    return native_handle_ != -1;
}

} // namespace socketlab::net
