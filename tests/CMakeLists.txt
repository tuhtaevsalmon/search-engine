include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP ON
)

if(MINGW)
    set(gtest_disable_pthreads ON CACHE BOOL "" FORCE)
endif()

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(search_engine_test
    test_inverted_index.cpp
    test_search_server.cpp
    ../src/converter_json.cpp
    ../src/inverted_index.cpp
    ../src/search_server.cpp
)

target_include_directories(search_engine_test PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)

target_link_libraries(search_engine_test 
    PRIVATE 
    gtest_main 
    nlohmann_json::nlohmann_json
)

enable_testing()
include(GoogleTest)
gtest_discover_tests(search_engine_test)
