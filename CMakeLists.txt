cmake_minimum_required(VERSION 3.14)
project(tervid CXX)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG v6.1.9)
FetchContent_MakeAvailable(ftxui)

add_executable(tervid main.cpp RawImage.cpp VideoPlayer.cpp)
find_package(Threads REQUIRED)
target_link_libraries(tervid PRIVATE ftxui::screen ftxui::dom ftxui::component)