cmake_minimum_required(VERSION 3.10)

project(fwork)

find_package(OpenCV REQUIRED)

file(GLOB SRC_FILES
    "${PROJECT_SOURCE_DIR}/*.cpp"
)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build")

add_executable(${CMAKE_PROJECT_NAME} ${SRC_FILES})


target_link_libraries(${CMAKE_PROJECT_NAME} PRIVATE ${OpenCV_LIBS})

target_compile_features(${CMAKE_PROJECT_NAME} PRIVATE cxx_std_17)