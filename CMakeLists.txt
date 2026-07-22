cmake_minimum_required(VERSION 3.20)

project(SocketLab VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if (NOT UNIX)
    message(FATAL_ERROR "O SocketLab usa a API de sockets POSIX e requer um sistema Unix.")
endif()

function(enable_socketlab_warnings target)
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
endfunction()

add_library(socketlab_net
    src/net/socket.cpp
)
target_include_directories(socketlab_net PUBLIC src)
enable_socketlab_warnings(socketlab_net)

add_library(socketlab_protocol
    src/protocol/packet.cpp
)
target_include_directories(socketlab_protocol PUBLIC src)
target_link_libraries(socketlab_protocol PUBLIC socketlab_net)
enable_socketlab_warnings(socketlab_protocol)

add_executable(socketlab_server src/server/main.cpp)
target_link_libraries(socketlab_server PRIVATE socketlab_protocol)
enable_socketlab_warnings(socketlab_server)

add_executable(socketlab_client src/client/main.cpp)
target_link_libraries(socketlab_client PRIVATE socketlab_protocol)
enable_socketlab_warnings(socketlab_client)

add_executable(socketlab_packet_test tests/packet_test.cpp)
target_link_libraries(socketlab_packet_test PRIVATE socketlab_protocol)
enable_socketlab_warnings(socketlab_packet_test)

enable_testing()
add_test(NAME packet_writer COMMAND socketlab_packet_test)
add_test(
    NAME tcp_sessions
    COMMAND /bin/sh ${CMAKE_CURRENT_SOURCE_DIR}/tests/tcp_sessions.sh
            $<TARGET_FILE:socketlab_server>
            $<TARGET_FILE:socketlab_client>
)
