cmake_minimum_required(VERSION 3.16)
project(ShowtimeManager LANGUAGES CXX)

# Forcar padrao C++20 (necessario para concepts e ranges)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Sanitizers opcionais. TSan nao pode ser combinado com ASan/UBSan.
option(SHOWTIME_ENABLE_ASAN "Ativar AddressSanitizer/UBSan em builds Debug" ON)
option(SHOWTIME_ENABLE_TSAN "Ativar ThreadSanitizer em builds Debug" OFF)
option(SHOWTIME_USE_BUNDLED_CATCH_SHIM "Usar shim local de Catch2 quando FetchContent nao for desejado" OFF)

if(SHOWTIME_ENABLE_ASAN AND SHOWTIME_ENABLE_TSAN)
    message(FATAL_ERROR "Escolha apenas um sanitizer: ASan/UBSan ou TSan.")
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND SHOWTIME_ENABLE_TSAN)
    message(STATUS "ThreadSanitizer ativo (Modo Debug)")
    add_compile_options(-fsanitize=thread)
    add_link_options(-fsanitize=thread)
elseif(CMAKE_BUILD_TYPE STREQUAL "Debug" AND SHOWTIME_ENABLE_ASAN)
    message(STATUS "AddressSanitizer/UBSan ativo (Modo Debug)")
    add_compile_options(-fsanitize=address,undefined -fno-sanitize=leak)
    add_link_options(-fsanitize=address,undefined -fno-sanitize=leak)
endif()

# ---- nlohmann/json como header local (sem FetchContent) ----
add_library(nlohmann_json INTERFACE)
target_include_directories(nlohmann_json INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/src/third_party)

# ---- Biblioteca de dominio ----
set(DOMAIN_SOURCES
    src/Movie.cpp
    src/Room.cpp
    src/Schedule.cpp
    src/Session.cpp
    src/Ticket.cpp
)

add_library(showtime_domain ${DOMAIN_SOURCES})
target_include_directories(showtime_domain PUBLIC src)
target_link_libraries(showtime_domain PUBLIC nlohmann_json)
target_compile_options(showtime_domain PRIVATE -Wall -Wextra -Wpedantic)

# ---- Executavel principal (console) ----
add_executable(showtime_manager src/main.cpp)
target_link_libraries(showtime_manager PRIVATE showtime_domain)
target_compile_options(showtime_manager PRIVATE -Wall -Wextra -Wpedantic)

# ---- Testes com Catch2 v3 via FetchContent (Q5) ----
include(CTest)
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/CTestCustom.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/CTestCustom.cmake
    COPYONLY
)

if(BUILD_TESTING)
    if(NOT SHOWTIME_USE_BUNDLED_CATCH_SHIM)
        include(FetchContent)
        find_package(Catch2 3 QUIET)
        if(NOT Catch2_FOUND)
            FetchContent_Declare(Catch2
                GIT_REPOSITORY https://github.com/catchorg/Catch2.git
                GIT_TAG        v3.5.2
            )
            FetchContent_MakeAvailable(Catch2)
        endif()
    endif()

    if(TARGET Catch2::Catch2WithMain)
        add_executable(testes tests/test_tp3.cpp)
        target_link_libraries(testes PRIVATE showtime_domain Catch2::Catch2WithMain)
    else()
        message(STATUS "Catch2 v3 indisponivel; usando shim local de compatibilidade")
        add_executable(testes tests/test_tp3.cpp tests/catch2_main.cpp)
        target_include_directories(testes PRIVATE tests)
        target_link_libraries(testes PRIVATE showtime_domain)
    endif()

    target_compile_options(testes PRIVATE -Wall -Wextra -Wpedantic)
    add_test(NAME testes COMMAND testes)
    set_tests_properties(testes PROPERTIES ENVIRONMENT "ASAN_OPTIONS=detect_leaks=0")
endif()

# ---- Interface Grafica com Qt6 (Q6) ----
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND)
    message(STATUS "Qt6 encontrado — compilando interface grafica")
    qt_standard_project_setup()
    qt_add_executable(gui
        src/gui_main.cpp
        src/main_window.cpp
        src/main_window.hpp
    )
    target_link_libraries(gui PRIVATE showtime_domain Qt6::Widgets)
    target_compile_options(gui PRIVATE -Wall -Wextra -Wpedantic)
else()
    message(STATUS "Qt6 nao encontrado — interface grafica desabilitada")
endif()
