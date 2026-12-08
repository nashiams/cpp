cmake_minimum_required(VERSION 3.25)
project(pickygit VERSION 0.0.1 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
include(cmake/warnings.cmake)
find_package(nlohmann_json CONFIG REQUIRED)
find_package(doctest CONFIG REQUIRED)

file(GLOB core_sources CONFIGURE_DEPENDS src/core/*.cpp)
configure_file(src/core/version.cpp.in version.cpp @ONLY)
add_library(pickygit_core STATIC ${core_sources} ${CMAKE_CURRENT_BINARY_DIR}/version.cpp)
target_include_directories(pickygit_core PUBLIC src/core/include)
target_link_libraries(pickygit_core PRIVATE nlohmann_json::nlohmann_json)

add_executable(pickygit src/main.cpp)
target_link_libraries(pickygit PRIVATE pickygit_core)

enable_testing()
file(GLOB unit_sources CONFIGURE_DEPENDS tests/unit/*.cpp)
add_executable(pickygit_unit ${unit_sources})
set_source_files_properties(tests/unit/main.cpp PROPERTIES
  COMPILE_DEFINITIONS DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN)
target_compile_definitions(pickygit_unit PRIVATE DOCTEST_CONFIG_USE_STD_HEADERS)
target_link_libraries(pickygit_unit PRIVATE pickygit_core doctest::doctest)
add_test(NAME unit COMMAND pickygit_unit)

add_executable(pickygit_assert_probe tests/bin/assert_probe.cpp)
target_link_libraries(pickygit_assert_probe PRIVATE pickygit_core)
add_test(NAME bin COMMAND ${CMAKE_COMMAND}
  -DPICKYGIT=$<TARGET_FILE:pickygit> -DPROBE=$<TARGET_FILE:pickygit_assert_probe>
  -P ${PROJECT_SOURCE_DIR}/tests/bin/pickygit.cmake)
