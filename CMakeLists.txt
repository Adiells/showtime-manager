cmake_minimum_required(VERSION 3.15)
project(ShowtimeManager LANGUAGES CXX)

# Forçar padrão C++ moderno e eficiente
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Configuração do AddressSanitizer para modo Debug (Teste 7)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message(STATUS "AddressSanitizer ativo (Modo Debug)")
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

# Buscar todos os arquivos .cpp dentro da pasta src/
file(GLOB_RECURSE SOURCES "src/*.cpp" "src/*.hpp")

# Definir o executável final do projeto
add_executable(showtime_manager ${SOURCES})

# Incluir o diretório de cabeçalhos
target_include_directories(showtime_manager PRIVATE src)
