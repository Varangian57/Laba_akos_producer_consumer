cmake_minimum_required(VERSION 3.10)
project(Lab2_TextProcessing LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(lab2
    main.cpp
    ContactProcessor.cpp
    TextProducer.cpp
    TextConsumer.cpp
)

target_link_libraries(lab2 pthread)
