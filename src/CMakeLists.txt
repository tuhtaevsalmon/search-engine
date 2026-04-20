add_executable(search_engine
    main.cpp
    converter_json.cpp
    inverted_index.cpp
    search_server.cpp
)

target_include_directories(search_engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../include)

target_link_libraries(search_engine PRIVATE nlohmann_json::nlohmann_json)
