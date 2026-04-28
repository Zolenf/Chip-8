cmake_minimum_required(VERSION 3.21)

# Nazwa projektu
project(Chip8Emulator)

# Standard C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. Pobieranie biblioteki SDL2 prosto ze źródeł
include(FetchContent)

FetchContent_Declare(
    SDL2
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG        release-2.30.2
)

FetchContent_MakeAvailable(SDL2)

# 2. Dodaj pliki źródłowe
add_executable(${PROJECT_NAME} 
    main.cpp 
    chip8.cpp
)

# 3. Powiąż biblioteki
# Linkujemy SDL2. Ścieżki include dodadzą się automatycznie.
# Dodajemy też SDL2main, co bywa wymagane na Windowsie do prawidłowego punktu wejścia (WinMain).
target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2 SDL2::SDL2main)

# 4. Automatyczne kopiowanie plików .dll obok .exe po zbudowaniu projektu na Windowsie
if(WIN32)
    add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_RUNTIME_DLLS:${PROJECT_NAME}> $<TARGET_FILE_DIR:${PROJECT_NAME}>
        COMMAND_EXPAND_LISTS
    )
endif()