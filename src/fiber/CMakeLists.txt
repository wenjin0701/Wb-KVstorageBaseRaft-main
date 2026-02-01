# Fiber CMakeLists.txt

# Add the test executable
add_executable(test_fiber test_fiber.cpp)

# Include directories
target_include_directories(test_fiber PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/common/include
)

# Link libraries
target_link_libraries(test_fiber PRIVATE
    pthread
)

# Set C++ standard
target_compile_features(test_fiber PRIVATE cxx_std_11)
