cmake_minimum_required(VERSION 3.10)

project(StudentsPostgresApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(students_app src/main.cpp)

target_link_libraries(students_app pqxx pq)
