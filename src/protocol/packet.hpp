#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>

namespace socketlab::net {
class Socket;
}

namespace socketlab::protocol {

constexpr std::size_t packet_header_size = 4;
constexpr std::size_t maximum_payload_size = 4096;

class PacketWriter {
public:
    // A moldura contém quatro bytes de tamanho em ordem de rede e, depois,
    // exatamente os bytes da mensagem. O formato é nosso e ainda não depende
    // de opcode ou serialização de objetos.
    [[nodiscard]] static std::optional<std::string> text(std::string_view payload);
};

class PacketReader {
public:
    // A leitura precisa acumular chamadas recv(): TCP pode entregar apenas
    // parte do cabeçalho ou do payload em cada chamada.
    [[nodiscard]] static std::optional<std::string> text(const net::Socket& socket);
};

} // namespace socketlab::protocol
