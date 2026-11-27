cmake_minimum_required(VERSION 3.16)
project(estudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Biblioteca com as classes de domínio do estúdio musical
add_library(estudio_lib
    src/trilha_audio.cpp
    src/trilha_voz.cpp
    src/trilha_sintetizador.cpp
    src/trilha_bateria.cpp
    src/sessao_gravacao.cpp
)

target_include_directories(estudio_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# Portão de avisos estrito da Unidade I com -Werror na biblioteca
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

# Executável do programa que se liga à biblioteca
add_executable(estudio_app
    src/main.cpp
)

target_link_libraries(estudio_app PRIVATE estudio_lib)
