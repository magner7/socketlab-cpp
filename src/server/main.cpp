#include "app/port.hpp"
#include "net/socket.hpp"
#include "protocol/packet.hpp"

#include <charconv>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <system_error>

namespace {

constexpr int connection_backlog = 4;

struct ServerOptions {
    std::uint16_t port = socketlab::app::default_port;
    std::optional<std::size_t> session_limit;
};

std::optional<std::size_t> parse_session_limit(std::string_view text) {
    std::size_t value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);
    if (error != std::errc{} || end != text.data() + text.size() || value == 0) {
        return std::nullopt;
    }
    return value;
}

std::optional<ServerOptions> parse_arguments(int argc, char* argv[]) {
    if (argc > 3) {
        return std::nullopt;
    }

    ServerOptions options;
    if (argc >= 2) {
        const auto port = socketlab::app::parse_port(argv[1]);
        if (!port) {
            return std::nullopt;
        }
        options.port = *port;
    }

    if (argc == 3) {
        options.session_limit = parse_session_limit(argv[2]);
        if (!options.session_limit) {
            return std::nullopt;
        }
    }
    return options;
}

bool send_greeting(const socketlab::net::Socket& client, std::size_t session_number) {
    const std::string message = "Olá do SocketLab! Sessão #" +
                                std::to_string(session_number);
    const auto packet = socketlab::protocol::PacketWriter::text(message);
    return packet && client.send_all(*packet);
}

} // namespace

int main(int argc, char* argv[]) {
    const auto options = parse_arguments(argc, argv);
    if (!options) {
        std::cerr << "Uso: socketlab_server [porta] [quantidade de sessões]\n";
        return 1;
    }

    auto listener = socketlab::net::Socket::create_tcp();
    if (!listener || !listener->bind_to_port(options->port) ||
        !listener->listen_for_connections(connection_backlog)) {
        std::cerr << "Não foi possível preparar o servidor: "
                  << std::strerror(errno) << '\n';
        return 1;
    }

    std::cout << "Servidor escutando em 0.0.0.0:" << options->port << '\n';
    std::size_t sessions_served = 0;
    while (!options->session_limit || sessions_served < *options->session_limit) {
        auto client = listener->accept_connection();
        if (!client) {
            std::cerr << "Não foi possível aceitar a conexão: "
                      << std::strerror(errno) << '\n';
            return 1;
        }

        ++sessions_served;
        const bool sent = send_greeting(*client, sessions_served);
        if (!sent) {
            std::cerr << "Não foi possível enviar a sessão #" << sessions_served
                      << ": " << std::strerror(errno) << '\n';
            return 1;
        }
        std::cout << "Sessão #" << sessions_served << " concluída.\n";
    }

    std::cout << sessions_served << " sessão(ões) atendida(s). Encerrando o exemplo.\n";
    return 0;
}
