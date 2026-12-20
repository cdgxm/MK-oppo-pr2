cmake_minimum_required(VERSION 3.16)

project(MK_oppo_pr2 LANGUAGES CXX)

add_executable(mk_oppo_pr2 pr1_kashubsky.cpp)

target_compile_features(mk_oppo_pr2 PRIVATE cxx_std_20)
set_target_properties(mk_oppo_pr2 PROPERTIES
    CXX_STANDARD 20
    CXX_STANDARD_REQUIRED YES
    CXX_EXTENSIONS NO
)

if(MSVC)
    target_compile_options(mk_oppo_pr2 PRIVATE /W4 /permissive- /utf-8)
else()
    target_compile_options(mk_oppo_pr2 PRIVATE -Wall -Wextra -Wpedantic)
endif()

# The program reads input.txt from its working directory.
configure_file(input.txt input.txt COPYONLY)
