#i read the documentation for writing a CMakeLists.txt file, but i didnt want to waste too much time writing this

#the two essential calls
cmake_minimum_required(VERSION 3.14) #pi :)
project(Veryn C CXX) #yeah, this will be about Veryn

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
)
FetchContent_Declare(
    tmx
    GIT_REPOSITORY https://github.com/baylej/tmx.git
    GIT_TAG master
)
FetchContent_MakeAvailable(raylib tmx)

file(DOWNLOAD
    https://raw.githubusercontent.com/RobLoach/raylib-tmx/master/include/raylib-tmx.h
    "${CMAKE_CURRENT_BINARY_DIR}/include/raylib-tmx.h"
)

#remember to add new source files here as the project grows (e.g., main.cpp player.cpp world.cpp)
add_executable(${PROJECT_NAME}
    main.cpp
    raylib_tmx_imp.c
)

target_include_directories(${PROJECT_NAME} PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/include")
target_link_libraries(${PROJECT_NAME} PRIVATE raylib tmx) #only raylib stuff, nothing fancy
target_compile_definitions(${PROJECT_NAME} PRIVATE ASSETS_PATH="${CMAKE_CURRENT_SOURCE_DIR}/assets/")