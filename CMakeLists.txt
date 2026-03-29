cmake_minimum_required(VERSION 3.14)
project(geoPhotoAPI)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PostgreSQL REQUIRED)

add_executable(geoPhotoAPI
        main.cpp
        db.cpp
)

target_include_directories(geoPhotoAPI PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${PostgreSQL_INCLUDE_DIRS}
)

target_link_libraries(geoPhotoAPI PRIVATE
        ${PostgreSQL_LIBRARIES}
)