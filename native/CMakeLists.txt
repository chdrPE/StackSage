cmake_minimum_required(VERSION 3.16)
project(stacksage_native LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
add_library(stacksage STATIC src/agent.cpp)
target_include_directories(stacksage PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(ss_collect src/collector.cpp)
target_link_libraries(ss_collect PRIVATE stacksage)

add_executable(ss_parse src/parser.cpp)
target_link_libraries(ss_parse PRIVATE stacksage)

add_executable(hot_loop ../demos/hot_loop/main.cpp)
target_link_libraries(hot_loop PRIVATE stacksage)