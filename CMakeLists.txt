cmake_minimum_required(VERSION 3.20)

set(ProjectName "CppTasks")
project(${ProjectName} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/O2)
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang|Intel|IntelLLVM")
    add_compile_options(-O2)
endif()

include_directories(include)

add_subdirectory(run)
