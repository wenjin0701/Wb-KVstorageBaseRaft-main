#include "wbfiber.h"
#include <iostream>
#include <string>
#include <cassert>
#include <atomic>

void test_fiber_basic() {
    std::cout << "=== Testing Fiber Basic Operations ===" << std::endl;
    
    std::atomic<int> counter(0);
    
    // Create an IO manager with 2 threads
    wbfiber::IOManager ioManager(2, false, "TestIOManager");
    
    // Test 1: Schedule a fiber
    std::cout << "Test 1: Scheduling a fiber" << std::endl;
    ioManager.scheduler([&counter]() {
        std::cout << "Fiber 1 started" << std::endl;
        counter++;  // Increment counter
        std::cout << "Fiber 1 finished, counter: " << counter << std::endl;
    });
    
    // Test 2: Schedule multiple fibers
    std::cout << "Test 2: Scheduling multiple fibers" << std::endl;
    for (int i = 0; i < 5; i++) {
        ioManager.scheduler([i, &counter]() {
            std::cout << "Fiber " << i + 2 << " started" << std::endl;
            // Simulate some work
            wbfiber::Fiber::ptr fiber = wbfiber::Fiber::GetThis();
            std::cout << "Fiber " << i + 2 << " yielded" << std::endl;
            fiber->yield();  // Yield to other fibers
            std::cout << "Fiber " << i + 2 << " resumed" << std::endl;
            counter++;
            std::cout << "Fiber " << i + 2 << " finished, counter: " << counter << std::endl;
        });
    }
    
    // Test 3: Test fiber ID
    std::cout << "Test 3: Testing fiber ID" << std::endl;
    ioManager.scheduler([]() {
        uint64_t fiberId = wbfiber::Fiber::GetCurFiberID();
        std::cout << "Current fiber ID: " << fiberId << std::endl;
        assert(fiberId > 0);
    });
    
    // Test 4: Test total fiber count
    std::cout << "Test 4: Testing total fiber count" << std::endl;
    ioManager.scheduler([]() {
        uint64_t totalFibers = wbfiber::Fiber::TotalFiberNum();
        std::cout << "Total fibers created: " << totalFibers << std::endl;
        assert(totalFibers > 0);
    });
    
    // Stop the IO manager
    ioManager.stop();
    
    std::cout << "Final counter value: " << counter << std::endl;
    assert(counter == 6);  // 1 + 5 fibers
    
    std::cout << "=== All fiber basic tests passed! ===" << std::endl;
}

void test_fiber_timer() {
    std::cout << "\n=== Testing Fiber Timer ===" << std::endl;
    
    std::atomic<int> timerCounter(0);
    
    // Create an IO manager with 1 thread
    wbfiber::IOManager ioManager(1, false, "TestTimerIOManager");
    
    // Test 1: Schedule a timer
    std::cout << "Test 1: Scheduling a timer" << std::endl;
    uint64_t timerId = ioManager.addTimer(1000, [&timerCounter]() {
        std::cout << "Timer 1 triggered" << std::endl;
        timerCounter++;
    }, false);
    
    // Test 2: Schedule a recurring timer
    std::cout << "Test 2: Scheduling a recurring timer" << std::endl;
    uint64_t recurringTimerId = ioManager.addTimer(500, [&timerCounter]() {
        std::cout << "Recurring timer triggered, counter: " << timerCounter << std::endl;
        timerCounter++;
    }, true);
    
    // Wait for some time to let timers trigger
    std::cout << "Waiting for timers to trigger..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    // Cancel the recurring timer
    ioManager.cancelTimer(recurringTimerId);
    std::cout << "Recurring timer canceled" << std::endl;
    
    // Wait a bit more
    std::this_thread::sleep_for(std::chrono::seconds(1));
    
    // Stop the IO manager
    ioManager.stop();
    
    std::cout << "Final timer counter value: " << timerCounter << std::endl;
    assert(timerCounter >= 3);  // At least 3 triggers (1 from one-time, 2 from recurring)
    
    std::cout << "=== All fiber timer tests passed! ===" << std::endl;
}

int main() {
    test_fiber_basic();
    test_fiber_timer();
    std::cout << "\n=== All fiber tests passed! ===" << std::endl;
    return 0;
}
