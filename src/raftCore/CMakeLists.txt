# RaftCore CMakeLists.txt

# Add the test executable
add_executable(test_raft test_raft.cpp)

# Include directories
target_include_directories(test_raft PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/common/include
    ${CMAKE_SOURCE_DIR}/src/raftRpcPro/include
    ${CMAKE_SOURCE_DIR}/src/fiber/include
)

# Link libraries
target_link_libraries(test_raft PRIVATE
    boost_serialization
    boost_system
    pthread
)

# Set C++ standard
target_compile_features(test_raft PRIVATE cxx_std_11)
