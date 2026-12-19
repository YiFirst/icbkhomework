cmake_minimum_required(VERSION 3.10)

project(fwork)

find_package(OpenCV REQUIRED)

file(GLOB SRC_FILES
    "${PROJECT_SOURCE_DIR}/*.cpp"
)


set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/build")

foreach(SRC ${SRC_FILES})
    get_filename_component(EXE_NAME "${SRC}" NAME_WE)
    add_executable(${EXE_NAME} "${SRC}")
    target_link_libraries(${EXE_NAME} PRIVATE ${OpenCV_LIBS})
    target_compile_features(${EXE_NAME} PRIVATE cxx_std_17)
endforeach()