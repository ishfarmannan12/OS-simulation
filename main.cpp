#include <iostream>
#include "SimOS.hpp"


int main() {

    // Test 1 - NewProcess
    std::cout << "========== Test 1 ==========\n";

    {
        SimOS obj{3,16000000000ULL,4000};

        obj.NewProcess();
        obj.NewProcess();

        std::cout << obj.GetCPU() << std::endl;                  // Expected: 1
        std::cout << obj.GetReadyQueue().front() << std::endl;   // Expected: 2
    }

    // Test 2 - SimFork
    std::cout << "\n========== Test 2 ==========\n";

    {
        SimOS obj{2,8000,1000};

        obj.NewProcess();
        obj.SimFork();

        std::cout << obj.GetCPU() << std::endl;                  // Expected: 1
        std::cout << obj.GetReadyQueue().front() << std::endl;   // Expected: 2
        std::cout << obj.GetReadyQueue().size() << std::endl;    // Expected: 1
    }

    // Test 3 - Timer Interrupt
    std::cout << "\n========== Test 3 ==========\n";

    {
        SimOS obj{2,8000,1000};

        obj.NewProcess();
        obj.NewProcess();
        obj.NewProcess();

        obj.TimerInterrupt();

        std::cout << obj.GetCPU() << std::endl;                  // Expected: 2
        std::cout << obj.GetReadyQueue().front() << std::endl;   // Expected: 3
        std::cout << obj.GetReadyQueue().back() << std::endl;    // Expected: 1
    }

    // Test 4 - Disk Read Request
    std::cout << "\n========== Test 4 ==========\n";

    {
        SimOS obj{3,16000000000ULL,4000};

        obj.NewProcess();
        obj.NewProcess();

        obj.DiskReadRequest(2,"asd.txt");

        std::cout << obj.GetDisk(2).PID << std::endl;            // Expected: 1
        std::cout << obj.GetDisk(2).fileName << std::endl;       // Expected: asd.txt
        std::cout << obj.GetCPU() << std::endl;                  // Expected: 2
        std::cout << obj.GetReadyQueue().size() << std::endl;    // Expected: 0
    }

    // Test 5 - Disk Queue
    std::cout << "\n========== Test 5 ==========\n";

    {
        SimOS obj{1,8000,1000};

        obj.NewProcess();
        obj.NewProcess();
        obj.NewProcess();

        obj.DiskReadRequest(0,"FileA");

        obj.TimerInterrupt();
        obj.DiskReadRequest(0,"FileB");

        obj.TimerInterrupt();
        obj.DiskReadRequest(0,"FileC");

        std::cout << obj.GetDisk(0).PID << std::endl;                // Expected: 1
        std::cout << obj.GetDiskQueue(0).size() << std::endl;        // Expected: 2

        std::cout << obj.GetDiskQueue(0)[0].PID << std::endl;        // Expected: 2
        std::cout << obj.GetDiskQueue(0)[1].PID << std::endl;        // Expected: 3
    }

    // Test 6 - Disk Job Completed
    std::cout << "\n========== Test 6 ==========\n";

    {
        SimOS obj{1,8000,1000};

        obj.NewProcess();
        obj.NewProcess();

        obj.DiskReadRequest(0,"hello");

        obj.DiskJobCompleted(0);

        std::cout << obj.GetCPU() << std::endl;                  // Expected: 2
        std::cout << obj.GetReadyQueue().front() << std::endl;   // Expected: 1
    }

    // Test 7 - SimExit
    std::cout << "\n========== Test 7 ==========\n";

    {
        SimOS obj{2,8000,1000};

        obj.NewProcess();
        obj.NewProcess();

        obj.SimExit();

        std::cout << obj.GetCPU() << std::endl;                  // Expected: 2
        std::cout << obj.GetReadyQueue().size() << std::endl;    // Expected: 0
    }

    // Test 8 - SimWait (Zombie)
    std::cout << "\n========== Test 8 ==========\n";

    {
        SimOS obj{2,8000,1000};

        obj.NewProcess();

        obj.SimFork();

        obj.TimerInterrupt();

        obj.SimExit();

        std::cout << obj.GetCPU() << std::endl;                  // Expected: 1

        obj.SimWait();

        std::cout << obj.GetCPU() << std::endl;                  // Expected: 1
    }

    // Test 9 - Memory
    std::cout << "\n========== Test 9 ==========\n";

    {
        SimOS obj{1,4000,1000};

        obj.NewProcess();

        obj.AccessMemoryAddress(2500);

        MemoryUsage mem = obj.GetMemory();

        std::cout << mem.size() << std::endl;                    // Expected: 1
        std::cout << mem[0].pageNumber << std::endl;             // Expected: 2
        std::cout << mem[0].frameNumber << std::endl;            // Expected: 0
        std::cout << mem[0].PID << std::endl;                    // Expected: 1
    }

    // Test 10 - LRU
    std::cout << "\n========== Test 10 ==========\n";

    {
        SimOS obj{1,2000,1000};

        obj.NewProcess();

        obj.AccessMemoryAddress(100);
        obj.AccessMemoryAddress(1100);
        obj.AccessMemoryAddress(2100);

        MemoryUsage mem = obj.GetMemory();

        for (auto frame : mem) {

            std::cout << frame.frameNumber << " "
                      << frame.pageNumber << " "
                      << frame.PID << std::endl;
        }
    }

    // Test 11 - Invalid Disk
    std::cout << "\n========== Test 11 ==========\n";

    {
        SimOS obj{2,8000,1000};

        try {

            obj.GetDisk(5);

        }

        catch (std::out_of_range&) {

            std::cout << "PASS" << std::endl;
        }
    }

    // Test 12 - CPU Idle Exception
    std::cout << "\n========== Test 12 ==========\n";

    {
        SimOS obj{2,8000,1000};

        try {

            obj.TimerInterrupt();

        }

        catch (std::logic_error&) {

            std::cout << "PASS" << std::endl;
        }
    }

    return 0; 
}