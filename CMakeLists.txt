# define project
cmake_minimum_required(VERSION 3.10)
project(Lab7okam C)

# setting c17 standard
set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

# copy all the user data to the build folder
file(COPY ${CMAKE_CURRENT_SOURCE_DIR}/user_input_files DESTINATION ${CMAKE_CURRENT_BINARY_DIR})

# define executable
add_executable(okam main.c)
add_executable(edit edit_acm.c)
