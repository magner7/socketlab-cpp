#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace socketlab::net {

// Um socket é um recurso do sistema operacional. Esta classe garante que o
// descritor seja fechado mesmo quando o programa retorna cedo por causa de um
// erro. Assim, o restante do código não precisa lembrar de chamar close().
class Socket {
public:
    Socket() = default;
    explicit Socket(int native_handle);

    ~Socket();

    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;

    Socket(Socket&& other) noexcept;
    Socket& operator=(Socket&& other) noexcept;

    [[nodiscard]] static std::optional<Socket> create_tcp();

    // O listener usa estas operações antes de aceitar conexões.
    [[nodiscard]] bool bind_to_port(std::uint16_t port) const;
    [[nodiscard]] bool listen_for_connections(int backlog) const;
    [[nodiscard]] std::optional<Socket> accept_connection() const;

    // O cliente usa esta operação para iniciar a conexão com o servidor.
    [[nodiscard]] bool connect_to(std::string_view host, std::uint16_t port) const;

    // A primeira mensagem do laboratório é pequena e intencionalmente simples:
    // send_all garante que todos os bytes sejam enviados antes de retornar.
    [[nodiscard]] bool send_all(std::string_view message) const;
    [[nodiscard]] std::optional<std::string> receive_some(std::size_t max_bytes) const;

    [[nodiscard]] bool is_open() const noexcept;

private:
    int native_handle_ = -1;
};

} // namespace socketlab::net
