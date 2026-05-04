cmake_minimum_required(VERSION 3.25) # указывает версию cmake
project(Igra) # выстаавляет имя проекта

set(CMAKE_CXX_STANDARD 23) #ставит стандарт плюсов 23

include(FetchContent) #говорит cmake, что планируем скачивать библиотеки

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE) #флаги для графической библиотеки
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

add_executable(Igra main.cpp)
target_link_libraries(Igra raylib)