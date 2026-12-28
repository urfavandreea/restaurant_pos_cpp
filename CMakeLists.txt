cmake_minimum_required(VERSION 3.16)
project(RestaurantPOS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(pos_lib STATIC
    src/Product.cpp
    src/MenuCatalog.cpp
    src/OrderItem.cpp
    src/Order.cpp
    src/Table.cpp
    src/TableManager.cpp
    src/KitchenFormatter.cpp
    src/BarFormatter.cpp
    src/ReceiptFormatter.cpp
    src/Printer.cpp
    src/CommandProcessor.cpp
)
target_include_directories(pos_lib PUBLIC src)

add_executable(pos src/main.cpp)
target_link_libraries(pos PRIVATE pos_lib)

add_executable(test_pos tests/test_main.cpp)
target_link_libraries(test_pos PRIVATE pos_lib)

enable_testing()

add_test(NAME scenario_basic COMMAND test_pos)
set_tests_properties(scenario_basic PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")