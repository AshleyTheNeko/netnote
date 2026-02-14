add_executable(server
    src/network/listener.c
    src/network/socket.c
    src/data/players.c
    src/data/terrain.c
    src/data/apply.c
    src/main.c
)

target_link_libraries(server
    PRIVATE
        protocol
)

target_include_directories(server
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/protocol/include
)