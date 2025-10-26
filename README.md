# Pattern Call Manager

The Pattern Call Manager keeps track of your pattern calls and their status. Each pattern call has a unique ID, a name, a file location, and whether it's been called or skipped. You can:

- Look up patterns by their ID, name, or file location
- Track which patterns have been called and which were skipped
- Save your pattern data to CSV files and load them back later
- Use it safely in multi-threaded applications

The tool is particularly useful when you need to manage many patterns across a large project and want to keep track of their usage.

## Getting Started

Before you begin, you'll need a few things installed on your system:
- A modern C++ compiler (the project uses C++17 features)
- CMake version 3.10 or newer
- GoogleTest if you want to run the tests (recommended)

The project works best on Linux/Unix systems, though it should work on other platforms with minor adjustments.

## Building the Project

Building the project is straightforward. Here's what you need to do:

1. Create a build directory:
   - Open a terminal in the project root
   - Create and enter a new directory called "build"

2. Configure the project:
   - Run CMake to configure the project
   - This will check for all required components
   - If anything is missing, CMake will let you know

3. Build the software:
   - Use CMake to build the project
   - This will create the main program and test suite

The exact commands you'll need are:

1. From the project root directory:
   ```
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```

That's it! The software should now be built and ready to use.

## Testing the Project

I take testing seriously to ensure everything works as expected. To run the tests:

1. Make sure you've built the project as described above
2. From the build directory, run: `ctest -V`

The tests will run and show you detailed results. You should see all tests passing. If any test fails, it will show you exactly what went wrong.

## Project Organization

The project structure is organized as follows:

```
PatternCallManager/
├── include/                    # Interface definitions
│   ├── PatternCall.hpp        # Pattern call data structure
│   └── PatternCallSet.hpp     # Main collection management
│
├── src/                       # Implementation files
│   ├── main.cpp              # Program entry point
│   └── PatternCallSet.cpp    # Collection implementation
│
├── test/                      # Test suite
│   └── test_PatternCallSet.cpp
│
├── data/                      # Data files
│   ├── patterns_input.csv    # Input patterns
│   └── patterns_output.csv   # Generated output
│
├── build/                     # Build directory (generated)
│   └── ...                   # (Don't commit this folder)
│
├── CMakeLists.txt            # Build configuration
└── README.md                 # This documentation
```

## Common Tasks

Here are some typical things you might want to do:

1. Run the program:
   - After building, run from root directory `./build/PatternCallManager` 
   - It will read patterns from data/patterns_input.csv
   - It will check all query (Add Dummy tuple, Retrieve tuple by ID, name, pattern file, Skipped/Not Skipped)
   - Results will be saved to data/patterns_output.csv

2. Add new patterns:
   - You can edit patterns_input.csv directly
   - Or use the program to add patterns and save them

3. Check test coverage:
   - Run the tests from build folder `./test_PatternCallSet`
