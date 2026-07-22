#include "protocol/packet.hpp"

#include <cassert>
#include <string>

int main() {
    const auto packet = socketlab::protocol::PacketWriter::text("abc");
    assert(packet);
    assert(packet->size() == 7);
    assert((*packet)[0] == '\0');
    assert((*packet)[1] == '\0');
    assert((*packet)[2] == '\0');
    assert((*packet)[3] == '\3');
    assert(packet->substr(4) == "abc");

    const std::string oversized(socketlab::protocol::maximum_payload_size + 1, 'x');
    assert(!socketlab::protocol::PacketWriter::text(oversized));
    return 0;
}
