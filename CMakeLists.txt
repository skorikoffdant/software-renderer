cmake_minimum_required(VERSION 3.22)

project(SoftwareRenderer
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(SDL2 REQUIRED CONFIG)

add_executable(sandbox
    sandbox/main.cpp
    sandbox/Application.cpp
    sandbox/Window.cpp
)

if(TARGET SDL2::SDL2main)
    target_link_libraries(sandbox PRIVATE SDL2::SDL2main)
endif()

target_link_libraries(sandbox PRIVATE SDL2::SDL2)


add_library(renderer STATIC
    src/Framebuffer.cpp
    src/Rasterizer.cpp
)

target_include_directories(renderer PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(sandbox PRIVATE renderer)


enable_testing()


if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/FramebufferTests.cpp"
   AND EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/RasterizerTests.cpp")

    add_executable(framebuffer_tests
        tests/FramebufferTests.cpp
    )



    add_executable(rasterizer_tests
        tests/RasterizerTests.cpp
    )

    target_link_libraries(rasterizer_tests PRIVATE renderer)
    target_link_libraries(framebuffer_tests PRIVATE renderer)

    add_test(
        NAME RasterizerTests
        COMMAND rasterizer_tests
    )


    add_test(
        NAME FramebufferTests
        COMMAND framebuffer_tests
    )

endif()

