#pragma once

#include <charconv>
#include <cstdint>
#include <optional>
#include <string_view>
#include <system_error>

namespace socketlab::app {

constexpr std::uint16_t default_port = 4000;

// A porta chega como texto pela linha de comando. from_chars permite validar
// o texto inteiro sem aceitar acidentalmente entradas como "4000abc".
inline std::optional<std::uint16_t> parse_port(std::string_view text) {
    unsigned int value = 0;
    const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), value);

    if (error != std::errc{} || end != text.data() + text.size() || value == 0 || value > 65535) {
        return std::nullopt;
    }

    return static_cast<std::uint16_t>(value);
}

} // namespace socketlab::app
