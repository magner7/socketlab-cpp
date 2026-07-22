#include "app/port.hpp"
#include "net/socket.hpp"
#include "protocol/packet.hpp"

#include <cerrno>
#include <cstring>
#include <iostream>
#include <optional>

int main(int argc, char* argv[]) {
    if (argc > 2) {
        std::cerr << "Uso: socketlab_client [porta]\n";
        return 1;
    }

    const auto port = argc == 2
                          ? socketlab::app::parse_port(argv[1])
                          : std::optional<std::uint16_t>(socketlab::app::default_port);
    if (!port) {
        std::cerr << "Uso: socketlab_client [porta entre 1 e 65535]\n";
        return 1;
    }

    auto connection = socketlab::net::Socket::create_tcp();
    if (!connection || !connection->connect_to("127.0.0.1", *port)) {
        std::cerr << "Não foi possível conectar ao servidor: "
                  << std::strerror(errno) << '\n';
        return 1;
    }

    const auto message = socketlab::protocol::PacketReader::text(*connection);
    if (!message) {
        std::cerr << "Não foi possível ler um pacote válido ou a conexão foi encerrada.\n";
        return 1;
    }

    std::cout << "Mensagem recebida: " << *message << '\n';
    return 0;
}
