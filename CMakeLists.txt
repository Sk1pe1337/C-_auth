cmake_minimum_required(VERSION 3.16)
project(auth_service VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

find_library(PQXX_LIB pqxx REQUIRED)
find_library(PQ_LIB pq REQUIRED)

add_executable(auth_service
    src/main.cpp
    src/config.cpp
    src/db.cpp
    src/validator.cpp
    src/auth_handler.cpp
    src/password.cpp
)

target_include_directories(auth_service PRIVATE
    include
    Crow/include
    json/include
    /usr/include
)

target_link_libraries(auth_service PRIVATE
    Threads::Threads
    ${PQXX_LIB}
    ${PQ_LIB}
    crypt
)

target_compile_definitions(auth_service PRIVATE
    ASIO_STANDALONE
)
