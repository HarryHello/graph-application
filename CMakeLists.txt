cmake_minimum_required(VERSION 3.15)

project(graph_application)

if(MSVC)
    add_compile_options(/utf-8)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(
    ${CMAKE_SOURCE_DIR}/include/
    ${CMAKE_SOURCE_DIR}/include/graph/
    ${CMAKE_SOURCE_DIR}/test-headers/
    ${CMAKE_SOURCE_DIR}/3rdparty/Graphviz/include/
    )

file(GLOB_RECURSE SOURCES ${CMAKE_SOURCE_DIR}/src/*.cpp)

add_executable(${PROJECT_NAME} ${SOURCES})

# Link Graphviz libraries
target_link_libraries(${PROJECT_NAME} 
    ${CMAKE_SOURCE_DIR}/3rdparty/Graphviz/lib/*
    # ${CMAKE_SOURCE_DIR}/3rdparty/Graphviz/lib/cgraph.lib
    # ${CMAKE_SOURCE_DIR}/3rdparty/Graphviz/lib/cdt.lib
)