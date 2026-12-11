cmake_minimum_required(VERSION 3.10)

project(bayan VERSION 0.0.1)

if (MSVC)
    # Статическая линковка Boost, чтобы .exe не требовал DLL
    set(Boost_USE_STATIC_LIBS ON)
endif()

find_package(Boost REQUIRED COMPONENTS program_options)

add_executable(bayan main.cpp)

set_target_properties(bayan PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
)

target_link_libraries(bayan PRIVATE Boost::program_options)

if (MSVC)
    target_compile_options(bayan PRIVATE /W4 /utf-8)
else ()
    target_compile_options(bayan PRIVATE -Wall -Wextra -pedantic -Werror)
endif()

install(TARGETS bayan RUNTIME DESTINATION bin)

set(CPACK_GENERATOR DEB)

set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")

set(CPACK_PACKAGE_CONTACT example@example.com)
set(CPACK_DEBIAN_PACKAGE_SHLIBDEPS ON)

include(CPack)
