cmake_minimum_required(VERSION 3.15)
project(ShowtimeManager LANGUAGES CXX)

# Forcar padrao C++ moderno e eficiente
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Configuracao do AddressSanitizer para modo Debug
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "AddressSanitizer ativo (Modo Debug)")
    add_compile_options(-fsanitize=address,undefined -fno-sanitize=leak)
    add_link_options(-fsanitize=address,undefined -fno-sanitize=leak)
endif()

set(DOMAIN_SOURCES
    src/Movie.cpp
    src/Room.cpp
    src/Schedule.cpp
    src/Session.cpp
    src/Ticket.cpp
)

add_library(showtime_domain ${DOMAIN_SOURCES})
target_include_directories(showtime_domain PUBLIC src)
target_compile_options(showtime_domain PRIVATE -Wall -Wextra -Wpedantic)

add_executable(showtime_manager src/main.cpp)
target_link_libraries(showtime_manager PRIVATE showtime_domain)
target_compile_options(showtime_manager PRIVATE -Wall -Wextra -Wpedantic)

include(CTest)
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/CTestCustom.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/CTestCustom.cmake
    COPYONLY
)

if(BUILD_TESTING)
    option(SHOWTIME_FETCH_CATCH2 "Baixar Catch2 oficial via FetchContent" ON)

    if(SHOWTIME_FETCH_CATCH2)
        include(FetchContent)
        FetchContent_Declare(
            Catch2
            GIT_REPOSITORY https://github.com/catchorg/Catch2.git
            GIT_TAG v3.5.2
        )
        FetchContent_MakeAvailable(Catch2)

        add_executable(testes tests/test_tp2.cpp)
        target_link_libraries(testes PRIVATE showtime_domain Catch2::Catch2WithMain)
        target_compile_options(testes PRIVATE -Wall -Wextra -Wpedantic)

        include(Catch)
        catch_discover_tests(
            testes
            DISCOVERY_MODE PRE_TEST
            PROPERTIES ENVIRONMENT "ASAN_OPTIONS=detect_leaks=0"
        )
    else()
        add_executable(testes tests/test_tp2.cpp tests/catch2_main.cpp)
        target_include_directories(testes PRIVATE tests)
        target_link_libraries(testes PRIVATE showtime_domain)
        target_compile_options(testes PRIVATE -Wall -Wextra -Wpedantic)
        add_test(NAME testes COMMAND testes)
        set_tests_properties(testes PROPERTIES ENVIRONMENT "ASAN_OPTIONS=detect_leaks=0")
    endif()
endif()
