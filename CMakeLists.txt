cmake_minimum_required(VERSION 3.15)
project(THzSimulation VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Generate compile_commands.json for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build type
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Find ns-3
# ns-3 typically installs to /usr/local or can be in a custom location
# Users should set NS3_DIR if ns-3 is in a non-standard location

# First, try to find ns-3 in standard locations and parent directory
set(NS3_SEARCH_PATHS
    /usr/local/include
    /usr/include
    ${NS3_DIR}/include
    ${CMAKE_SOURCE_DIR}/../ns-3-dev/build/include
    ${CMAKE_SOURCE_DIR}/../ns-allinone-3.38/ns-3.38/build/include
    ${CMAKE_SOURCE_DIR}/../ns-allinone-3.37/ns-3.37/build/include
    ${CMAKE_SOURCE_DIR}/../ns-allinone-3.36/ns-3.36/build/include
)

find_path(NS3_INCLUDE_DIR
    NAMES ns3/core-module.h
    PATHS ${NS3_SEARCH_PATHS}
    PATH_SUFFIXES ns3
    NO_DEFAULT_PATH
)

# If not found, try default paths
if(NOT NS3_INCLUDE_DIR)
    find_path(NS3_INCLUDE_DIR
        NAMES ns3/core-module.h
        PATH_SUFFIXES ns3
    )
endif()

set(NS3_LIB_SEARCH_PATHS
    /usr/local/lib
    /usr/lib
    ${NS3_DIR}/lib
    ${CMAKE_SOURCE_DIR}/../ns-3-dev/build/lib
    ${CMAKE_SOURCE_DIR}/../ns-allinone-3.38/ns-3.38/build/lib
    ${CMAKE_SOURCE_DIR}/../ns-allinone-3.37/ns-3.37/build/lib
    ${CMAKE_SOURCE_DIR}/../ns-allinone-3.36/ns-3.36/build/lib
)

find_library(NS3_CORE_LIBRARY
    NAMES ns3.38-core-default ns3.37-core-default ns3.36-core-default 
          ns3-core libns3-core
    PATHS ${NS3_LIB_SEARCH_PATHS}
    NO_DEFAULT_PATH
)

# If not found, try default paths
if(NOT NS3_CORE_LIBRARY)
    find_library(NS3_CORE_LIBRARY
        NAMES ns3.38-core-default ns3.37-core-default ns3-core libns3-core
    )
endif()

if(NS3_INCLUDE_DIR AND NS3_CORE_LIBRARY)
    message(STATUS "Found ns-3 include directory: ${NS3_INCLUDE_DIR}")
    message(STATUS "Found ns-3 core library: ${NS3_CORE_LIBRARY}")
    
    # Get the library directory
    get_filename_component(NS3_LIBRARY_DIR ${NS3_CORE_LIBRARY} DIRECTORY)
    
    # Find all required ns-3 libraries
    set(NS3_REQUIRED_MODULES core network internet applications mobility flow-monitor netanim)
    foreach(module ${NS3_REQUIRED_MODULES})
        find_library(NS3_${module}_LIBRARY
            NAMES ns3.38-${module}-default ns3.37-${module}-default ns3.36-${module}-default
                  ns3-${module} libns3-${module}
            PATHS ${NS3_LIBRARY_DIR}
            NO_DEFAULT_PATH
        )
        if(NS3_${module}_LIBRARY)
            list(APPEND NS3_LIBRARIES ${NS3_${module}_LIBRARY})
            message(STATUS "Found ns-3 ${module} library: ${NS3_${module}_LIBRARY}")
        else()
            message(WARNING "ns-3 ${module} library not found")
        endif()
    endforeach()
    
    # Check for THz module in contrib directory
    set(THZ_MODULE_FOUND FALSE)
    if(EXISTS "${CMAKE_SOURCE_DIR}/ThZ_module/thz")
        message(STATUS "Found THz module in ThZ_module/thz")
        set(THZ_MODULE_FOUND TRUE)
    else()
        message(WARNING "THz module not found in ThZ_module/thz - simulation core will not compile")
    endif()
    
    set(NS3_FOUND TRUE)
else()
    message(WARNING "ns-3 not found. Simulation module will not be built.")
    message(WARNING "To build simulation components, install ns-3 or set NS3_DIR to the ns-3 installation directory.")
    message(STATUS "Building non-simulation components only (config, types, util, metrics)")
    set(NS3_FOUND FALSE)
    set(THZ_MODULE_FOUND FALSE)
endif()

# Find dependencies
# JSON parsing
find_path(JSON_INCLUDE_DIR
    NAMES nlohmann/json.hpp
    PATHS /usr/include /usr/local/include
)
if(JSON_INCLUDE_DIR)
    message(STATUS "Found nlohmann/json: ${JSON_INCLUDE_DIR}")
else()
    message(WARNING "nlohmann/json not found - configuration module will not compile")
endif()

# YAML parsing
find_path(YAML_INCLUDE_DIR
    NAMES yaml-cpp/yaml.h
    PATHS /usr/include /usr/local/include
)
find_library(YAML_LIBRARY
    NAMES yaml-cpp
    PATHS /usr/lib /usr/local/lib
)
if(YAML_INCLUDE_DIR AND YAML_LIBRARY)
    message(STATUS "Found yaml-cpp: ${YAML_INCLUDE_DIR}, ${YAML_LIBRARY}")
else()
    message(WARNING "yaml-cpp not found - YAML configuration support will not be available")
endif()

# Google Test
find_package(GTest QUIET)
if(GTest_FOUND)
    message(STATUS "Found Google Test")
    enable_testing()
else()
    message(WARNING "Google Test not found - tests will not be built")
endif()

# Optional: Python bindings
option(BUILD_PYTHON_BINDINGS "Build Python bindings with pybind11" OFF)
if(BUILD_PYTHON_BINDINGS)
    find_package(pybind11 QUIET)
    if(pybind11_FOUND)
        message(STATUS "Found pybind11 - Python bindings will be built")
    else()
        message(WARNING "pybind11 not found - Python bindings will not be built")
        message(WARNING "Install with: pip install pybind11")
        set(BUILD_PYTHON_BINDINGS OFF)
    endif()
endif()

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/include
)

if(NS3_FOUND AND NS3_INCLUDE_DIR)
    include_directories(${NS3_INCLUDE_DIR})
endif()

if(JSON_INCLUDE_DIR)
    include_directories(${JSON_INCLUDE_DIR})
endif()

if(YAML_INCLUDE_DIR)
    include_directories(${YAML_INCLUDE_DIR})
endif()

# Source files
# Create a library for the types module
add_library(thz_types
    src/types.cpp
    src/metrics.cpp
)

target_include_directories(thz_types PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# Create a library for the util module (exceptions, logging, etc.)
add_library(thz_util
    src/util/exceptions.cpp
    src/util/logger.cpp
)

target_include_directories(thz_util PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

# Create a library for the config module
if(JSON_INCLUDE_DIR AND YAML_LIBRARY)
    add_library(thz_config
        src/config/simulation_config.cpp
    )
    
    target_include_directories(thz_config PUBLIC
        ${CMAKE_SOURCE_DIR}/include
        ${JSON_INCLUDE_DIR}
        ${YAML_INCLUDE_DIR}
    )
    
    target_link_libraries(thz_config
        thz_types
        thz_util
        ${YAML_LIBRARY}
        crypto  # For SHA256 hashing
    )
    
    message(STATUS "Configuration module will be built")
    
    # Optional: Build config demo executable
    add_executable(config_demo src/config/config_demo.cpp)
    target_link_libraries(config_demo thz_config thz_types thz_util ${YAML_LIBRARY} crypto)
    message(STATUS "Configuration demo executable 'config_demo' created")
else()
    message(WARNING "Configuration module will not be built - missing dependencies")
endif()

# Create a library for the THz module
if(NS3_LIBRARIES AND THZ_MODULE_FOUND)
    # Try to find the THz library in ns-3
    find_library(NS3_THZ_LIBRARY
        NAMES ns3.38-thz-default ns3.37-thz-default ns3-thz libns3-thz
        PATHS ${NS3_LIBRARY_DIR}
        NO_DEFAULT_PATH
    )
    
    if(NS3_THZ_LIBRARY)
        message(STATUS "Found ns-3 THz library: ${NS3_THZ_LIBRARY}")
        list(APPEND NS3_LIBRARIES ${NS3_THZ_LIBRARY})
    else()
        message(WARNING "ns-3 THz library not found - you may need to build ns-3 with the THz module")
        message(WARNING "To build: cd ../ns-allinone-3.38/ns-3.38 && ./ns3 build")
    endif()
endif()

# Create a library for the simulation module
if(NS3_LIBRARIES AND THZ_MODULE_FOUND)
    add_library(thz_simulation
        src/sim/network_builder.cpp
        src/sim/node_configurator.cpp
        src/sim/mobility_manager.cpp
        src/sim/protocol_configurator.cpp
        src/sim/application_manager.cpp
        src/sim/simulation_runner.cpp
    )
    
    target_include_directories(thz_simulation PUBLIC
        ${CMAKE_SOURCE_DIR}/include
        ${NS3_INCLUDE_DIR}
    )
    
    target_link_libraries(thz_simulation
        thz_config
        thz_types
        thz_util
        ${NS3_LIBRARIES}
    )
    
    message(STATUS "Simulation module will be built")
else()
    message(WARNING "Simulation module will not be built - missing ns-3 or THz module")
endif()

# Create a library for the metrics module
add_library(thz_metrics
    src/metrics/trace_parser.cpp
    src/metrics/metrics_calculator.cpp
    src/metrics/metrics_exporter.cpp
)

target_include_directories(thz_metrics PUBLIC
    ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(thz_metrics
    thz_types
    thz_util
)

message(STATUS "Metrics module will be built")

# Create a library for the execution module
if(NS3_LIBRARIES AND THZ_MODULE_FOUND)
    add_library(thz_exec
        src/exec/simulation_executor.cpp
        src/exec/result_cache.cpp
        src/exec/batch_executor.cpp
    )
    
    target_include_directories(thz_exec PUBLIC
        ${CMAKE_SOURCE_DIR}/include
        ${NS3_INCLUDE_DIR}
    )
    
    target_link_libraries(thz_exec
        thz_config
        thz_types
        thz_util
        thz_sim
        ${NS3_LIBRARIES}
    )
    
    message(STATUS "Execution module will be built")
else()
    message(WARNING "Execution module will not be built - missing ns-3 or THz module")
endif()

# Tests (will be added when Google Test is available)
if(GTest_FOUND)
    add_subdirectory(tests)
endif()

# Python bindings (optional)
if(BUILD_PYTHON_BINDINGS AND pybind11_FOUND)
    pybind11_add_module(thz_sim python/bindings.cpp)
    
    target_include_directories(thz_sim PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/src
        ${NS3_INCLUDE_DIR}
    )
    
    target_link_libraries(thz_sim PRIVATE
        thz_config
        thz_types
        thz_util
        thz_metrics
    )
    
    # Only link simulation and execution modules if ns-3 is available
    if(NS3_LIBRARIES AND THZ_MODULE_FOUND)
        target_link_libraries(thz_sim PRIVATE
            thz_sim
            thz_exec
            ${NS3_LIBRARIES}
        )
    endif()
    
    message(STATUS "Python bindings module 'thz_sim' will be built")
    message(STATUS "After building, the module can be imported in Python: import thz_sim")
endif()

# Documentation
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    message(STATUS "Found Doxygen - documentation target available")
    configure_file(${CMAKE_SOURCE_DIR}/docs/Doxyfile.in ${CMAKE_BINARY_DIR}/Doxyfile @ONLY)
    add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_BINARY_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Generating API documentation with Doxygen"
        VERBATIM
    )
else()
    message(STATUS "Doxygen not found - documentation target not available")
endif()

# Main executable
if(NS3_LIBRARIES AND THZ_MODULE_FOUND AND JSON_INCLUDE_DIR AND YAML_LIBRARY)
    add_executable(thz_sim src/main.cpp)
    
    target_include_directories(thz_sim PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${NS3_INCLUDE_DIR}
        ${JSON_INCLUDE_DIR}
        ${YAML_INCLUDE_DIR}
    )
    
    target_link_libraries(thz_sim
        thz_config
        thz_types
        thz_util
        thz_simulation
        thz_exec
        thz_metrics
        ${NS3_LIBRARIES}
        ${YAML_LIBRARY}
        crypto
    )
    
    message(STATUS "Main executable 'thz_sim' will be built")
else()
    message(WARNING "Main executable will not be built - missing dependencies")
    if(NOT NS3_LIBRARIES)
        message(WARNING "  - ns-3 libraries not found")
    endif()
    if(NOT THZ_MODULE_FOUND)
        message(WARNING "  - THz module not found")
    endif()
    if(NOT JSON_INCLUDE_DIR)
        message(WARNING "  - nlohmann/json not found")
    endif()
    if(NOT YAML_LIBRARY)
        message(WARNING "  - yaml-cpp not found")
    endif()
endif()

# Print summary
message(STATUS "")
message(STATUS "=== Configuration Summary ===")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "ns-3 found: ${NS3_FOUND}")
if(NS3_FOUND)
    message(STATUS "THz module found: ${THZ_MODULE_FOUND}")
endif()
message(STATUS "nlohmann/json found: ${JSON_INCLUDE_DIR}")
message(STATUS "yaml-cpp found: ${YAML_LIBRARY}")
message(STATUS "Google Test found: ${GTest_FOUND}")
message(STATUS "Doxygen found: ${DOXYGEN_FOUND}")
if(BUILD_PYTHON_BINDINGS)
    message(STATUS "pybind11 found: ${pybind11_FOUND}")
endif()
message(STATUS "")
message(STATUS "Modules to be built:")
message(STATUS "  - Types module: YES")
message(STATUS "  - Util module: YES")
if(JSON_INCLUDE_DIR AND YAML_LIBRARY)
    message(STATUS "  - Config module: YES")
else()
    message(STATUS "  - Config module: NO (missing dependencies)")
endif()
if(NS3_FOUND AND THZ_MODULE_FOUND)
    message(STATUS "  - Simulation module: YES")
else()
    message(STATUS "  - Simulation module: NO (ns-3 or THz module not found)")
endif()
message(STATUS "  - Metrics module: YES")
if(NS3_FOUND AND THZ_MODULE_FOUND)
    message(STATUS "  - Execution module: YES")
else()
    message(STATUS "  - Execution module: NO (ns-3 or THz module not found)")
endif()
if(BUILD_PYTHON_BINDINGS AND pybind11_FOUND)
    message(STATUS "  - Python bindings: YES")
else()
    message(STATUS "  - Python bindings: NO (BUILD_PYTHON_BINDINGS=${BUILD_PYTHON_BINDINGS})")
endif()
message(STATUS "============================")
message(STATUS "")
