//SimOS.hpp
// Ishfar Mannan

#pragma once

#include <string>
#include <vector>
#include <queue>
#include <deque>
#include <unordered_map>


struct FileReadRequest{
    int  PID{0};
    std::string fileName{""};   
};

 
struct MemoryItem{
    unsigned long long pageNumber;
    unsigned long long frameNumber;
    int PID; // PID of the process using this frame of memory
};

 
using MemoryUsage = std::vector<MemoryItem>;

 
constexpr int NO_PROCESS{ 0 };


class SimOS{
    public:

        SimOS(int numberOfDisks, unsigned long long amountOfRAM, unsigned int pageSize);

        void NewProcess();

        void SimFork();

        void SimExit();  

        void SimWait();

        void TimerInterrupt();

        void DiskReadRequest(int diskNumber, std::string fileName);

        void DiskJobCompleted(int diskNumber);

        void AccessMemoryAddress(unsigned long long address);

        int GetCPU();

        std::deque<int> GetReadyQueue();

        MemoryUsage GetMemory();

        FileReadRequest GetDisk(int diskNumber);

        std::deque<FileReadRequest> GetDiskQueue(int diskNumber);

    private:

        struct Process{
            int PID;
            int parentPID;
            std::vector<int> children;
            bool wait{false};
            bool zombie{false};
        };

        struct Frame{
            int PID{NO_PROCESS};
            unsigned long long pageNumber{0};
            unsigned long long recentUsed{0};
            bool taken{false};
        };

        struct Disk{
            FileReadRequest currJob;
            std::deque<FileReadRequest> queue;
        };

        int CPU_PID;

        int next_PID;

        unsigned int pageSize_;

        unsigned long long totalFrames;

        unsigned long long timeStamp;

        std::deque<int> readyQueue;

        std::unordered_map<int, Process> processes;

        std::vector<Disk> disks;

        std::vector<Frame> memoryFrames;

        void CPUSchedule();

        void remove_ReadyQueue(int pid);

        bool contains_ZombieChild(int pid);

        int get_ZombieChild(int pid);

        void remove_DiskQueues(int pid);

        void releaseMemory(int pid);

        void terminateProcess(int pid);

        void confirmDiskNumber(int diskNumber) const;

        int find_Frame(unsigned long long pageNumber, int pid);

        int find_free_Frame();

        int find_recent_Frame();
};

        


