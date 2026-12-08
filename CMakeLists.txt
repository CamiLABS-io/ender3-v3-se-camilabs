cmake_minimum_required(VERSION 3.16)
project(Ender3_Control_Center_Camilabs VERSION 1.4.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT WIN32)
    message(FATAL_ERROR "Ender 3 V3 SE — Camilabs.io is a native Win32 application and requires Windows (MSVC or MinGW-w64).")
endif()

add_executable(Ender3_Control_Center WIN32
    src/main.cpp
    src/app.rc
)

target_include_directories(Ender3_Control_Center PRIVATE src)

if(MSVC)
    # Static C++ runtime (/MT) -> single portable .exe with ZERO external Visual C++ DLLs required!
    set_property(TARGET Ender3_Control_Center PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    target_compile_options(Ender3_Control_Center PRIVATE /O2 /EHsc /utf-8 /W3)
else()
    # MinGW-w64 static standalone build
    target_compile_definitions(Ender3_Control_Center PRIVATE UNICODE _UNICODE)
    target_compile_options(Ender3_Control_Center PRIVATE -O2 -Wall)
    target_link_options(Ender3_Control_Center PRIVATE -municode -mwindows -static -static-libgcc -static-libstdc++)
endif()

target_link_libraries(Ender3_Control_Center PRIVATE
    comctl32
    comdlg32
    shell32
    ole32
    setupapi
    gdi32
    user32
    advapi32
)
