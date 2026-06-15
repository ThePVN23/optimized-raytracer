cmake_minimum_required(VERSION 3.10)

project(InOneWeekend)

add_executable(InOneWeekend
    main.cc
)

target_link_libraries(InOneWeekend
    gdi32
    user32
)

set_property(TARGET InOneWeekend PROPERTY CXX_STANDARD 20)