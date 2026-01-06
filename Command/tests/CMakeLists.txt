cmake_minimum_required(VERSION 3.30)
project(parserTest LANGUAGES CXX)

# Find Boost
find_package(Boost REQUIRED COMPONENTS unit_test_framework)

# Add executable with all source files
add_executable(parseInputTest 
    parseInputTest.cpp
    cmdParserTestData.cpp
    ../parseInput.cpp
)

add_executable(reconstructInputTest 
    reconstructInputTest.cpp
    cmdParserTestData.cpp
    ../reconstructInput.cpp
    ../parseInput.cpp
)

# Include directories
target_include_directories(parseInputTest 
    PRIVATE 
        ../ 
        ${Boost_INCLUDE_DIRS}
)

target_include_directories(reconstructInputTest 
    PRIVATE 
        ../ 
        ${Boost_INCLUDE_DIRS}
)

# Link libraries
target_link_libraries(parseInputTest 
    PRIVATE 
        Boost::unit_test_framework
)

# Link libraries
target_link_libraries(reconstructInputTest 
    PRIVATE 
        Boost::unit_test_framework
)
# Set C++ standard
set_target_properties(parseInputTest PROPERTIES
    CXX_STANDARD 17
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF
)
