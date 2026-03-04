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
    if(TARGET thz_simulation)
        add_executable(network_builder_test network_builder_test.cpp)
        target_link_libraries(network_builder_test thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME NetworkBuilderTest COMMAND network_builder_test)
        
        message(STATUS "Test target 'network_builder_test' created")
        
        # NetworkBuilder verification test
        add_executable(network_builder_verification_test network_builder_verification_test.cpp)
        target_link_libraries(network_builder_verification_test thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME NetworkBuilderVerificationTest COMMAND network_builder_verification_test)
        
        message(STATUS "Test target 'network_builder_verification_test' created")
        
        # NodeConfigurator test
        add_executable(node_configurator_test node_configurator_test.cpp)
        target_link_libraries(node_configurator_test thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME NodeConfiguratorTest COMMAND node_configurator_test)
        
        message(STATUS "Test target 'node_configurator_test' created")
        
        # NodeConfigurator verification test
        add_executable(node_configurator_verification_test node_configurator_verification_test.cpp)
        target_link_libraries(node_configurator_verification_test thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME NodeConfiguratorVerificationTest COMMAND node_configurator_verification_test)
        
        message(STATUS "Test target 'node_configurator_verification_test' created")
        
        # MobilityManager test
        add_executable(mobility_manager_test mobility_manager_test.cpp)
        target_link_libraries(mobility_manager_test thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME MobilityManagerTest COMMAND mobility_manager_test)
        
        message(STATUS "Test target 'mobility_manager_test' created")
        
        # ProtocolConfigurator verification test
        add_executable(protocol_configurator_verification_test protocol_configurator_verification_test.cpp)
        target_link_libraries(protocol_configurator_verification_test thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME ProtocolConfiguratorVerificationTest COMMAND protocol_configurator_verification_test)
        
        message(STATUS "Test target 'protocol_configurator_verification_test' created")
        
        # ApplicationManager verification test
        add_executable(application_manager_verification_test application_manager_verification_test.cpp)
        target_link_libraries(application_manager_verification_test thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME ApplicationManagerVerificationTest COMMAND application_manager_verification_test)
        
        message(STATUS "Test target 'application_manager_verification_test' created")
        
        # SimulationRunner verification test
        add_executable(simulation_runner_verification_test simulation_runner_verification_test.cpp)
        target_link_libraries(simulation_runner_verification_test thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME SimulationRunnerVerificationTest COMMAND simulation_runner_verification_test)
        
        message(STATUS "Test target 'simulation_runner_verification_test' created")
    endif()
    
    # SimulationExecutor test (only if execution module is built)
    if(TARGET thz_exec)
        add_executable(simulation_executor_test simulation_executor_test.cpp)
        target_link_libraries(simulation_executor_test thz_exec thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME SimulationExecutorTest COMMAND simulation_executor_test)
        
        message(STATUS "Test target 'simulation_executor_test' created")
        
        # ResultCache test
        add_executable(result_cache_test result_cache_test.cpp)
        target_link_libraries(result_cache_test thz_exec thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME ResultCacheTest COMMAND result_cache_test)
        
        message(STATUS "Test target 'result_cache_test' created")
        
        # BatchExecutor test
        add_executable(batch_executor_test batch_executor_test.cpp)
        target_link_libraries(batch_executor_test thz_exec thz_simulation thz_config thz_types thz_util ${NS3_LIBRARIES} GTest::GTest GTest::Main)
        add_test(NAME BatchExecutorTest COMMAND batch_executor_test)
        
        message(STATUS "Test target 'batch_executor_test' created")
    endif()
    
    # TraceParser test (only if metrics module is built)
    if(TARGET thz_metrics)
        add_executable(trace_parser_test trace_parser_test.cpp)
        target_link_libraries(trace_parser_test thz_metrics thz_types thz_util GTest::GTest GTest::Main)
        add_test(NAME TraceParserTest COMMAND trace_parser_test)
        
        message(STATUS "Test target 'trace_parser_test' created")
        
        # MetricsCalculator test
        add_executable(metrics_calculator_test metrics_calculator_test.cpp)
        target_link_libraries(metrics_calculator_test thz_metrics thz_types thz_util GTest::GTest GTest::Main)
        add_test(NAME MetricsCalculatorTest COMMAND metrics_calculator_test)
        
        message(STATUS "Test target 'metrics_calculator_test' created")
        
        # MetricsExporter test
        add_executable(metrics_exporter_test metrics_exporter_test.cpp)
        target_link_libraries(metrics_exporter_test thz_metrics thz_types thz_util GTest::GTest GTest::Main)
        add_test(NAME MetricsExporterTest COMMAND metrics_exporter_test)
        
        message(STATUS "Test target 'metrics_exporter_test' created")
    endif()
    
    # CLI test (documentation test - doesn't require full build)
    add_executable(cli_test cli_test.cpp)
    target_link_libraries(cli_test GTest::GTest GTest::Main)
    add_test(NAME CLITest COMMAND cli_test)
    
    message(STATUS "Test target 'cli_test' created")
    
    # Integration tests (require all modules)
    if(TARGET thz_exec AND TARGET thz_metrics AND TARGET thz_simulation)
        add_executable(end_to_end_test integration/end_to_end_test.cpp)
        target_link_libraries(end_to_end_test 
            thz_exec 
            thz_metrics 
            thz_simulation 
            thz_config 
            thz_types 
            thz_util 
            ${NS3_LIBRARIES} 
            GTest::GTest 
            GTest::Main)
        add_test(NAME EndToEndTest COMMAND end_to_end_test)
        
        message(STATUS "Test target 'end_to_end_test' created")
        
        add_executable(batch_execution_test integration/batch_execution_test.cpp)
        target_link_libraries(batch_execution_test 
            thz_exec 
            thz_metrics 
            thz_simulation 
            thz_config 
            thz_types 
            thz_util 
            ${NS3_LIBRARIES} 
            GTest::GTest 
            GTest::Main)
        add_test(NAME BatchExecutionTest COMMAND batch_execution_test)
        
        message(STATUS "Test target 'batch_execution_test' created")
        
        add_executable(cache_test integration/cache_test.cpp)
        target_link_libraries(cache_test 
            thz_exec 
            thz_metrics 
            thz_simulation 
            thz_config 
            thz_types 
            thz_util 
            ${NS3_LIBRARIES} 
            GTest::GTest 
            GTest::Main)
        add_test(NAME CacheTest COMMAND cache_test)
        
        message(STATUS "Test target 'cache_test' created")
    endif()
endif()
