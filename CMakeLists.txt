cmake_minimum_required(VERSION 3.16)
project(estudio LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ESTUDIO_COM_GUI "Compila o front-end grafico em Qt 6" ON)

set(ESTUDIO_AVISOS_PORTAO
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

target_compile_options(estudio_lib PRIVATE ${ESTUDIO_AVISOS_PORTAO})

add_executable(estudio_app
    src/main.cpp
)

target_compile_options(estudio_app PRIVATE ${ESTUDIO_AVISOS_PORTAO})
target_link_libraries(estudio_app PRIVATE estudio_lib)

if(ESTUDIO_COM_GUI)
    set(CMAKE_AUTOMOC ON)
    find_package(Qt6 REQUIRED COMPONENTS Widgets)

    add_executable(estudio_gui
        src/gui/main_gui.cpp
        src/gui/janela_estudio.cpp
        src/gui/janela_estudio.hpp
    )

    target_compile_options(estudio_gui PRIVATE ${ESTUDIO_AVISOS_PORTAO})
    target_link_libraries(estudio_gui PRIVATE estudio_lib Qt6::Widgets)
endif()
