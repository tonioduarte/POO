cmake_minimum_required(VERSION 3.16)
project(estudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(estudio_lib
    src/trilha_audio.cpp
    src/trilha_voz.cpp
    src/trilha_sintetizador.cpp
    src/trilha_bateria.cpp
    src/erros_estudio.cpp
    src/configuracao_canal.cpp
)

target_include_directories(estudio_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(estudio_lib PRIVATE
    -Wall
    -Wextra
    -Wpedantic
    -Wshadow
    -Wold-style-cast
    -Wcast-align
    -Wconversion
    -Wsign-conversion
    -Wnon-virtual-dtor
    -Wdouble-promotion
    -Wformat=2
    -Werror
)

add_executable(estudio_app
    src/main.cpp
)

target_link_libraries(estudio_app PRIVATE estudio_lib)
