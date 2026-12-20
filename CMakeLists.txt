cmake_minimum_required(VERSION 3.16)

project(MK_oppo_pr2 LANGUAGES CXX)

set(PROJECT_SOURCES
    src/lesson.cpp
    src/lesson_parser.cpp
    src/lesson_repository.cpp
    src/lesson_service.cpp
)

function(configure_project_target target)
    target_compile_features(${target} PRIVATE cxx_std_20)
    set_target_properties(${target} PROPERTIES
        CXX_STANDARD 20
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
    )
    target_include_directories(${target} PRIVATE include)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endfunction()

add_executable(mk_oppo_pr2 pr1_kashubsky.cpp ${PROJECT_SOURCES})
configure_project_target(mk_oppo_pr2)

add_custom_command(TARGET mk_oppo_pr2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/input.txt"
            "$<TARGET_FILE_DIR:mk_oppo_pr2>/input.txt"
    VERBATIM
)

include(CTest)
if(BUILD_TESTING)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.15.2.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    )
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(mk_oppo_pr2_tests
        tests/lesson_test.cpp
        tests/lesson_parser_test.cpp
        tests/lesson_repository_test.cpp
        tests/lesson_service_test.cpp
        ${PROJECT_SOURCES}
    )
    configure_project_target(mk_oppo_pr2_tests)
    target_link_libraries(mk_oppo_pr2_tests PRIVATE GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(mk_oppo_pr2_tests)
endif()
