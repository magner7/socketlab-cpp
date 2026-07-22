#include "protocol/packet.hpp"

#include "net/socket.hpp"

#include <cstdint>

namespace socketlab::protocol {

namespace {

void append_network_u32(std::string& output, std::uint32_t value) {
    for (int shift = 24; shift >= 0; shift -= 8) {
        output.push_back(static_cast<char>((value >> shift) & 0xffu));
    }
}

std::uint32_t read_network_u32(std::string_view bytes) {
    std::uint32_t value = 0;
    for (const unsigned char byte : bytes) {
        value = (value << 8) | byte;
    }
    return value;
}

std::optional<std::string> read_exact(const net::Socket& socket, std::size_t byte_count) {
    std::string result;
    result.reserve(byte_count);

    while (result.size() < byte_count) {
        const auto chunk = socket.receive_some(byte_count - result.size());
        if (!chunk || chunk->empty()) {
            return std::nullopt;
        }
        result += *chunk;
    }

    return result;
}

} // namespace

std::optional<std::string> PacketWriter::text(std::string_view payload) {
    if (payload.size() > maximum_payload_size) {
        return std::nullopt;
    }

    std::string packet;
    packet.reserve(packet_header_size + payload.size());
    append_network_u32(packet, static_cast<std::uint32_t>(payload.size()));
    packet.append(payload);
    return packet;
}

std::optional<std::string> PacketReader::text(const net::Socket& socket) {
    const auto header = read_exact(socket, packet_header_size);
    if (!header) {
        return std::nullopt;
    }

    const auto payload_size = read_network_u32(*header);
    if (payload_size > maximum_payload_size) {
        return std::nullopt;
    }

    return read_exact(socket, payload_size);
}

} // namespace socketlab::protocol
