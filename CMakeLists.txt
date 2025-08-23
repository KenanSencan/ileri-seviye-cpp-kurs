cmake_minimum_required(VERSION 3.28)
set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_CMAKE}")
project(Kurs)

set(CMAKE_CXX_STANDARD 23)

include(GNUInstallDirs)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR})
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_LIBDIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/${CMAKE_INSTALL_BINDIR})

find_package(SFML CONFIG REQUIRED system window graphics network audio)

add_executable(Kurs main.cpp Managers/GameManager.h Managers/GameManager.cpp Managers/Globals.h Managers/Globals.cpp
        Core/GameClass.cpp
        Core/GameClass.h
        Core/GameObjectBase.cpp
        Core/GameObjectBase.h
        GameObjects/TempObject.cpp
        GameObjects/TempObject.h
        GameObjects/Animation/Animation.cpp
        GameObjects/Animation/Animation.h)

target_link_libraries(Kurs PRIVATE
        sfml-audio
        sfml-graphics
        sfml-network
        sfml-system
        sfml-window
)

target_compile_definitions(Kurs PRIVATE RESOURCE_PATH="${CMAKE_SOURCE_DIR}/Resources")

if (WIN32)
    target_link_libraries(Kurs PRIVATE sfml-main)
endif ()