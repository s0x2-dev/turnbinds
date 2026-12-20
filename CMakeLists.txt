cmake_minimum_required(VERSION 3.28.3)

set(CMAKE_CONFIGURATION_TYPES "Debug;Release")

project(turnbinds LANGUAGES CXX)

add_executable(turnbinds)

set_source_files_properties(
    "${CMAKE_CURRENT_SOURCE_DIR}/src/turnbinds.rc"
    PROPERTIES OBJECT_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/turnbinds.ico"
)

file(GLOB_RECURSE src CONFIGURE_DEPENDS src/*.cpp src/*.rc)
target_sources(turnbinds PRIVATE ${src})

target_include_directories(turnbinds PRIVATE src)

target_compile_features(turnbinds PRIVATE cxx_std_23)
target_compile_options(turnbinds PRIVATE -Wall -Werror -Wvla)

target_link_libraries(turnbinds PRIVATE version pathcch)

target_link_options(turnbinds PRIVATE
    -static
    $<$<CONFIG:Release>:-Wl,--strip-all>
)

install(TARGETS turnbinds RUNTIME DESTINATION .)
install(FILES LICENSE.md DESTINATION .)

option(BUILD_TESTING "Build turn timing tests" OFF)
if(BUILD_TESTING)
    enable_testing()
    add_executable(mouse_move_test tests/mouse_move_state.cpp)
    target_compile_features(mouse_move_test PRIVATE cxx_std_23)
    add_test(NAME mouse_move COMMAND mouse_move_test)
endif()
