# Executable target for the unit tests
add_executable(unit-tests)

target_link_libraries(
    unit-tests
    PRIVATE
        samplelib
        Catch2::Catch2WithMain
        myproject::build_options
)

target_sources(
    unit-tests
    PRIVATE
        "test-calculator.cpp"
        "test-tokenizer.cpp"
        "test-date.cpp"
        "test-parser.cpp"
        "test-value.cpp"
        "test-address.cpp"
        "test-table.cpp"
        "test-commands.cpp"
        "test-csvHandler.cpp"
)

# Automatically register all tests
catch_discover_tests(unit-tests ADD_TAGS_AS_LABELS)
