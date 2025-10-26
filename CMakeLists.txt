# ============================================================================
# PatternCallManager Build Configuration
# ============================================================================

# --- Project Configuration ---
cmake_minimum_required(VERSION 3.10)
project(PatternCallManager 
        LANGUAGES CXX
        DESCRIPTION "Pattern call tuple management system with thread-safe operations"
        VERSION 1.0.0)

# --- Compiler Settings ---
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# --- Include Directories ---
# Add project's include directory for header files
include_directories(${CMAKE_SOURCE_DIR}/include)

# --- Main Executable ---
add_executable(PatternCallManager
    src/main.cpp
    src/PatternCallSet.cpp
)

# --- Testing Configuration ---
enable_testing()
find_package(GTest REQUIRED)

# Build and configure the test executable
add_executable(test_PatternCallSet 
    test/test_PatternCallSet.cpp
    src/PatternCallSet.cpp
)

# Link against GTest and pthread (required for thread-safe operations)
target_link_libraries(test_PatternCallSet 
    PRIVATE 
        GTest::GTest 
        GTest::Main 
        pthread
)

# Register the test with CTest
add_test(
    NAME PatternCallSetTest 
    COMMAND test_PatternCallSet
)