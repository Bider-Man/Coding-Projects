cmake_minimum_required(VERSION 3.16)
project(spider-shell VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(nlohmann_json REQUIRED)
find_package(Threads REQUIRED)

add_library(core STATIC
    core/ipc_client.cpp
    # add other core files later
)

target_link_libraries(core
    nlohmann_json::nlohmann_json
    Threads::Threads
)

add_executable(spider-shell
    main.cpp
    modules/cheatsheet/keybinds.cpp
)

target_link_libraries(spider-shell
    core
    nlohmann_json::nlohmann_json
)

target_include_directories(spider-shell PRIVATE ${CMAKE_SOURCE_DIR})
