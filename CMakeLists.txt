cmake_minimum_required(VERSION 3.10)
project(GrowlauncherCore CXX)

set(CMAKE_CXX_STANDARD 17)

# Sertakan header Lua (sesuaikan path jika berbeda)
find_package(Lua REQUIRED)
include_directories(${LUA_INCLUDE_DIR})

add_executable(growlauncher_core main.cpp)
target_link_libraries(growlauncher_core ${LUA_LIBRARIES})
