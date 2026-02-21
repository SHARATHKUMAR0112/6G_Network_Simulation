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
    
    # Metrics test
    add_executable(metrics_test metrics_test.cpp)
    target_link_libraries(metrics_test thz_types GTest::GTest GTest::Main)
    add_test(NAME MetricsTest COMMAND metrics_test)
    
    message(STATUS "Test target 'metrics_test' created")
    
    # Exceptions test
    add_executable(exceptions_test exceptions_test.cpp)
    target_link_libraries(exceptions_test thz_util GTest::GTest GTest::Main)
    add_test(NAME ExceptionsTest COMMAND exceptions_test)
    
    message(STATUS "Test target 'exceptions_test' created")
    
    # Logger test
    add_executable(logger_test logger_test.cpp)
    target_link_libraries(logger_test thz_util GTest::GTest GTest::Main)
    add_test(NAME LoggerTest COMMAND logger_test)
    
    message(STATUS "Test target 'logger_test' created")
    
    # Logger simple test
    add_executable(logger_simple_test logger_simple_test.cpp)
    target_link_libraries(logger_simple_test thz_util GTest::GTest GTest::Main)
    add_test(NAME LoggerSimpleTest COMMAND logger_simple_test)
    
    message(STATUS "Test target 'logger_simple_test' created")
    
    # Config test (only if config module is built)
    if(TARGET thz_config)
        add_executable(config_test config_test.cpp)
        target_link_libraries(config_test thz_config thz_types thz_util GTest::GTest GTest::Main)
        add_test(NAME ConfigTest COMMAND config_test)
        
        message(STATUS "Test target 'config_test' created")
    endif()
    
    # NetworkBuilder test (only if simulation module is built)
    if(TARGET thz_sim)
        add_executable(network_builder_test network_builder_test.cpp)
        target_link_libraries(network_builder_test thz_sim thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME NetworkBuilderTest COMMAND network_builder_test)
        
        message(STATUS "Test target 'network_builder_test' created")
        
        # NetworkBuilder verification test
        add_executable(network_builder_verification_test network_builder_verification_test.cpp)
        target_link_libraries(network_builder_verification_test thz_sim thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME NetworkBuilderVerificationTest COMMAND network_builder_verification_test)
        
        message(STATUS "Test target 'network_builder_verification_test' created")
        
        # NodeConfigurator test
        add_executable(node_configurator_test node_configurator_test.cpp)
        target_link_libraries(node_configurator_test thz_sim thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME NodeConfiguratorTest COMMAND node_configurator_test)
        
        message(STATUS "Test target 'node_configurator_test' created")
        
        # NodeConfigurator verification test
        add_executable(node_configurator_verification_test node_configurator_verification_test.cpp)
        target_link_libraries(node_configurator_verification_test thz_sim thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME NodeConfiguratorVerificationTest COMMAND node_configurator_verification_test)
        
        message(STATUS "Test target 'node_configurator_verification_test' created")
        
        # MobilityManager test
        add_executable(mobility_manager_test mobility_manager_test.cpp)
        target_link_libraries(mobility_manager_test thz_sim thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME MobilityManagerTest COMMAND mobility_manager_test)
        
        message(STATUS "Test target 'mobility_manager_test' created")
        
        # ProtocolConfigurator verification test
        add_executable(protocol_configurator_verification_test protocol_configurator_verification_test.cpp)
        target_link_libraries(protocol_configurator_verification_test thz_sim thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME ProtocolConfiguratorVerificationTest COMMAND protocol_configurator_verification_test)
        
        message(STATUS "Test target 'protocol_configurator_verification_test' created")
        
        # ApplicationManager verification test
        add_executable(application_manager_verification_test application_manager_verification_test.cpp)
        target_link_libraries(application_manager_verification_test thz_sim thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME ApplicationManagerVerificationTest COMMAND application_manager_verification_test)
        
        message(STATUS "Test target 'application_manager_verification_test' created")
    endif()
endif()
