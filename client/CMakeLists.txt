add_executable(netnote
    src/terminal/render.c
    src/terminal/camera.c
    src/network/socket.c
    src/terminal/input.c
    src/data/terrain.c
    src/data/players.c
    src/data/apply.c
    src/main.c
)

target_link_libraries(netnote
    PRIVATE
        protocol
)

target_include_directories(netnote
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${PROJECT_SOURCE_DIR}/protocol/include
)