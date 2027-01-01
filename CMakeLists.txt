cmake_minimum_required(VERSION 3.16)

project(pushk2pre3rdrop VERSION 0.2.1 LANGUAGES CXX)


# Опции компиляции
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/src/app_version.hpp.in
    ${CMAKE_CURRENT_BINARY_DIR}/generated/app_version.hpp
    @ONLY
)

# External submodules (read only)
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/extmods/vhlibplatform/CMakeLists.txt")
    message(FATAL_ERROR
        "Submodule src/extmods/vhlibplatform is not initialized. "
        "Run: git submodule update --init --recursive")
endif()
add_subdirectory(src/extmods/vhlibplatform)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/extmods/vhlibargs/CMakeLists.txt")
    message(FATAL_ERROR
        "Submodule src/extmods/vhlibargs is not initialized. "
        "Run: git submodule update --init --recursive")
endif()
add_subdirectory(src/extmods/vhlibargs)

if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/src/extmods/vhlibfsys/CMakeLists.txt")
    message(FATAL_ERROR
        "Submodule src/extmods/vhlibfsys is not initialized. "
        "Run: git submodule update --init --recursive")
endif()
add_subdirectory(src/extmods/vhlibfsys)

# Источники
file(GLOB_RECURSE source_list
    src/*
    src/mods/*
)

# External submodules are excluded from the project sources
list(FILTER source_list EXCLUDE REGEX "/src/extmods/")

# Исполняемый файл
add_executable(${PROJECT_NAME} ${source_list}
    src/funcsplit.cpp
    src/funcmerge.cpp
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/mods
    ${CMAKE_SOURCE_DIR}/src/mods/appargs
    ${CMAKE_CURRENT_BINARY_DIR}/generated
)

target_compile_definitions(${PROJECT_NAME} PRIVATE 
    APP_NAME_STR="${PROJECT_NAME}"
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    vhlib_platform
    vhlib_args
    vhlib_fsys
)

# Установка бинарника
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# python3 -m unittest discover -s tests

# cp pushk2pre3rdrop ~/bin