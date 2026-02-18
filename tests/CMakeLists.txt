# Test suite for 6G THz Simulation

# This file will be populated as test modules are implemented

# Unit tests
# add_subdirectory(unit)

# Property-based tests
# add_subdirectory(property)

# Integration tests
# add_subdirectory(integration)

# Placeholder test to verify Google Test integration
if(GTest_FOUND)
    add_executable(placeholder_test placeholder_test.cpp)
    target_link_libraries(placeholder_test GTest::GTest GTest::Main)
    add_test(NAME PlaceholderTest COMMAND placeholder_test)
    
    message(STATUS "Test target 'placeholder_test' created")
    
    # Types test
    add_executable(types_test types_test.cpp)
    target_link_libraries(types_test thz_types GTest::GTest GTest::Main)
    add_test(NAME TypesTest COMMAND types_test)
    
    message(STATUS "Test target 'types_test' created")
endif()
