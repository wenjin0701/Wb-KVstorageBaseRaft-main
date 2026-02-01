#include "raft.h"
#include "Persister.h"
#include <iostream>
#include <string>
#include <cassert>
#include <vector>
#include <memory>

void test_raft_basic() {
    std::cout << "=== Testing Raft Basic Operations ===" << std::endl;
    
    // Test 1: Create a Raft node
    std::cout << "Test 1: Creating a Raft node" << std::endl;
    
    // Create a persister
    auto persister = std::make_shared<Persister>(0);
    
    // Create a apply channel
    auto applyChan = std::make_shared<LockQueue<ApplyMsg>>();
    
    // Create a Raft node
    auto raftNode = std::make_shared<Raft>();
    
    // Initialize the Raft node with empty peers
    std::vector<std::shared_ptr<RaftRpcUtil>> peers;
    raftNode->init(peers, 0, persister, applyChan);
    
    // Test 2: Check initial state
    std::cout << "Test 2: Checking initial state" << std::endl;
    int term = -1;
    bool isLeader = false;
    raftNode->GetState(&term, &isLeader);
    
    std::cout << "Initial term: " << term << std::endl;
    std::cout << "Initial isLeader: " << isLeader << std::endl;
    
    assert(term == 0);  // Initial term should be 0
    assert(!isLeader);  // Initial state should be follower
    
    // Test 3: Test Start method
    std::cout << "Test 3: Testing Start method" << std::endl;
    Op op;
    op.Operation = "Put";
    op.Key = "testKey";
    op.Value = "testValue";
    op.ClientId = "testClient";
    op.RequestId = 1;
    
    int newLogIndex = -1;
    int newLogTerm = -1;
    bool startIsLeader = false;
    raftNode->Start(op, &newLogIndex, &newLogTerm, &startIsLeader);
    
    std::cout << "Start isLeader: " << startIsLeader << std::endl;
    std::cout << "New log index: " << newLogIndex << std::endl;
    std::cout << "New log term: " << newLogTerm << std::endl;
    
    assert(!startIsLeader);  // Should not be leader with no peers
    assert(newLogIndex == -1);  // Should not get a log index when not leader
    assert(newLogTerm == -1);  // Should not get a log term when not leader
    
    // Test 4: Test AppendEntries RPC
    std::cout << "Test 4: Testing AppendEntries RPC" << std::endl;
    raftRpcProctoc::AppendEntriesArgs args;
    args.set_term(1);
    args.set_leaderid(1);
    args.set_prevlogindex(0);
    args.set_prevlogterm(0);
    args.set_leadercommit(0);
    
    raftRpcProctoc::AppendEntriesReply reply;
    raftNode->AppendEntries1(&args, &reply);
    
    std::cout << "AppendEntries reply success: " << reply.success() << std::endl;
    std::cout << "AppendEntries reply term: " << reply.term() << std::endl;
    
    // Test 5: Test RequestVote RPC
    std::cout << "Test 5: Testing RequestVote RPC" << std::endl;
    raftRpcProctoc::RequestVoteArgs voteArgs;
    voteArgs.set_term(1);
    voteArgs.set_candidateid(1);
    voteArgs.set_lastlogindex(0);
    voteArgs.set_lastlogterm(0);
    
    raftRpcProctoc::RequestVoteReply voteReply;
    raftNode->RequestVote(&voteArgs, &voteReply);
    
    std::cout << "RequestVote reply granted: " << voteReply.votegranted() << std::endl;
    std::cout << "RequestVote reply term: " << voteReply.term() << std::endl;
    
    // Test 6: Test persist and readPersist
    std::cout << "Test 6: Testing persist and readPersist" << std::endl;
    raftNode->persist();
    std::string persistedData = persister->ReadRaftState();
    std::cout << "Persisted data size: " << persistedData.size() << std::endl;
    assert(persistedData.size() > 0);
    
    std::cout << "=== All raft basic tests passed! ===" << std::endl;
}

void test_raft_log_operations() {
    std::cout << "\n=== Testing Raft Log Operations ===" << std::endl;
    
    // Create a persister
    auto persister = std::make_shared<Persister>(0);
    
    // Create a apply channel
    auto applyChan = std::make_shared<LockQueue<ApplyMsg>>();
    
    // Create a Raft node
    auto raftNode = std::make_shared<Raft>();
    
    // Initialize the Raft node with empty peers
    std::vector<std::shared_ptr<RaftRpcUtil>> peers;
    raftNode->init(peers, 0, persister, applyChan);
    
    // Test 1: Test log operations
    std::cout << "Test 1: Testing log operations" << std::endl;
    
    // Get last log index and term
    int lastLogIndex = raftNode->getLastLogIndex();
    int lastLogTerm = raftNode->getLastLogTerm();
    std::cout << "Initial last log index: " << lastLogIndex << std::endl;
    std::cout << "Initial last log term: " << lastLogTerm << std::endl;
    
    // Test 2: Test GetRaftStateSize
    std::cout << "Test 2: Testing GetRaftStateSize" << std::endl;
    int stateSize = raftNode->GetRaftStateSize();
    std::cout << "Raft state size: " << stateSize << std::endl;
    assert(stateSize >= 0);
    
    std::cout << "=== All raft log tests passed! ===" << std::endl;
}

int main() {
    test_raft_basic();
    test_raft_log_operations();
    std::cout << "\n=== All raft tests passed! ===" << std::endl;
    return 0;
}
