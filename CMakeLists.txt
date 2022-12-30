cmake_minimum_required(VERSION 3.16)
project(PolygonGenerator
    VERSION 1.0.0.0
    LANGUAGES CXX
)

# include cmake files
include(cmake/gettext_helper.cmake)

# Remove trailing '\' and '/' at the end of the path, so can reliably compare
STRING(REGEX REPLACE "[/\\]+$" "" CMAKE_SOURCE_DIR ${CMAKE_SOURCE_DIR})
STRING(REGEX REPLACE "[/\\]+$" "" CMAKE_CURRENT_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})

# All output to binary dir (need for random.dll)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}")

# C17 & CPP20 use
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_compile_definitions(
    _CRT_SECURE_NO_WARNINGS

    BOOST_ATOMIC_NO_LIB
    BOOST_ATOMIC_DYN_LINK
    BOOST_FILESYSTEM_NO_LIB
    BOOST_FILESYSTEM_DYN_LINK
    BOOST_PROGRAM_OPTIONS_NO_LIB
    BOOST_PROGRAM_OPTIONS_DYN_LINK
)
# all warnings as errors
# https://stackoverflow.com/questions/2368811/how-to-set-warning-level-in-cmake
# https://cmake.org/cmake/help/latest/command/add_compile_options.html
if (MSVC)
    # warning all warnings as errors
    # add_compile_options(/Wall /WX)
    add_compile_options(/W4 /WX)
else()
    # lots of warnings and all warnings as errors
    add_compile_options(-Wall -Wextra -Wpedantic -Werror -Wno-deprecated -Wno-overlength-strings)
    if (CMAKE_BUILD_TYPE MATCHES "^[Rr]elease")
        # эти предупреждения возникают только в release версии, и относятся к системным заголовочным файлам
        # их нужно выключить, иначе сборка GeneratorResearch не работает
        add_compile_options(-Wno-stringop-overflow -Wno-array-bounds -Wno-restrict)
    endif()
endif()

# Find external libraries
set(Boost_NO_WARN_NEW_VERSIONS ON)

find_package(Boost 1.76.0 COMPONENTS program_options REQUIRED)
find_package(Intl REQUIRED)

# Link submodules as subdirectories
set(RANDOM_SHARED_LIBS ON)

if (NOT RANDOM_SHARED_LIBS)
    add_compile_definitions(RANDOM_STATIC_DEFINE)
endif()

add_subdirectory(ext/random)

# Preprocessing version.h.in to version.h
execute_process(
    COMMAND git rev-parse HEAD
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR}
    OUTPUT_VARIABLE GIT_COMMIT_HASH
    OUTPUT_STRIP_TRAILING_WHITESPACE
)
string(TIMESTAMP TODAY "%d%m%Y")
configure_file(
    src/version.hpp.in 
    src/version.hpp
)
include_directories(${PROJECT_BINARY_DIR}/src/)

# Add custom targets
add_custom_target(PrecompiledHeaders SOURCES
    src/stable.hpp
)
add_custom_target (AStyle SOURCES .astylerc)

#Configure gettext
set (GETTEXT_MO_DIR "${CMAKE_CURRENT_BINARY_DIR}/locales")
CONFIGURE_GETTEXT(
    DOMAIN "lang"
    TARGET_NAME "Executable-Gettext"
    SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp" "${CMAKE_CURRENT_SOURCE_DIR}/src/polygon_generator.cpp"
    POTFILE_DESTINATION "${CMAKE_CURRENT_SOURCE_DIR}/locales"
    POFILE_DESTINATION "${CMAKE_CURRENT_SOURCE_DIR}/locales"
    MOFILE_DESTINATION "${GETTEXT_MO_DIR}"
    INSTALL_DESTINATION "${GETTEXT_MO_DIR}"
    LANGUAGES "ru_RU"
    ALL
)

# Configure libraries
add_library(lib_polygon_generator 
    STATIC 
        src/polygon_generator.cpp
	    src/polygon_generator.hpp
)
target_precompile_headers(lib_polygon_generator 
    PRIVATE 
        src/stable.hpp
)
target_link_libraries(lib_polygon_generator 
    PRIVATE
        Intl::Intl
        Boost::program_options
        random::random
)

# Configure executable file
add_executable(Executable 
    src/main.cpp
)
set_target_properties(Executable 
    PROPERTIES 
        OUTPUT_NAME ${PROJECT_NAME}
)
target_link_libraries(Executable 
    lib_polygon_generator
)
target_precompile_headers(Executable
    REUSE_FROM
        lib_polygon_generator
)
add_dependencies(Executable 
    Executable-Gettext
)