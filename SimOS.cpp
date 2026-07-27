// SimOS.cpp
// Ishfar Mannan


#include "SimOS.hpp"
#include <stdexcept>

SimOS::SimOS(int numberOfDisks, unsigned long long amountOfRAM,unsigned int pageSize){
    CPU_PID = NO_PROCESS; // CPU starts idle
    next_PID = 1; // First process gets PID 1

    pageSize_ = pageSize; // Save page size
    totalFrames = amountOfRAM / pageSize; // Calculate number of frames

    timeStamp = 0;  // Used for LRU tracking
    
    disks = std::vector<Disk>(numberOfDisks); // Create all disks
    memoryFrames = std::vector<Frame>(totalFrames); // Create RAM frames
}

void SimOS::NewProcess(){
    Process process; // Creates a new process object
    process.PID = next_PID; // Assign the next available PID
    process.parentPID = NO_PROCESS; // New process has no parent
    processes[next_PID] = process; //Add process to process table

    if (CPU_PID == NO_PROCESS){  
        CPU_PID = next_PID; // If CPU is idle, run this process immediately 
    }
    else{
        readyQueue.push_back(next_PID); // Otherwise, place the process at the end of the ready queue
    }

    next_PID++; // Increment PID for the next new process
}

void SimOS::SimFork(){
    if (CPU_PID == NO_PROCESS){
        throw std::logic_error("CPU is idle"); // Cannot fork without a running process
    }

    Process child; // Create child process
    child.PID = next_PID; // Assign new PID
    child.parentPID = CPU_PID; // Current process becomes parent
    processes[next_PID] = child; // Store child in process table
    processes[CPU_PID].children.push_back(next_PID); // Add child to parent's list
    readyQueue.push_back(next_PID); // Child enters ready queue
    next_PID++; // Prepare next available PID
}

void SimOS::SimExit(){
    if (CPU_PID == NO_PROCESS){ // Cannot exit if no process is running
        throw std::logic_error("CPU is idle"); // Throw required exception
    }

    int exitPID = CPU_PID; // Save PID of process that is exiting
    Process& exitProcess = processes[exitPID]; // Reference the exiting process

    for (int childPID : exitProcess.children){ // Loop through all children
        terminateProcess(childPID); // Cascading termination of descendants
    }

    releaseMemory(exitPID); // Free all RAM used by this process
    remove_DiskQueues(exitPID);  // Remove process from all disk activity

    CPU_PID = NO_PROCESS;  // CPU becomes idle

    int parentPID = exitProcess.parentPID;   // Get parent PID

    if (parentPID != NO_PROCESS){  // If process has a parent
        if (processes[parentPID].wait){  // If parent is waiting
            processes[parentPID].wait = false; // Parent no longer waiting
            readyQueue.push_back(parentPID); // Parent becomes runnable
            processes.erase(exitPID);  // Remove child completely
        }
        else{
            processes[exitPID].zombie = true;   // Child becomes zombie
        }
    }
    else{
        processes.erase(exitPID);  // No parent, remove immediately
    }

    CPUSchedule();   // Give CPU to next ready process
}

void SimOS::SimWait(){
    if (CPU_PID == NO_PROCESS){ // Must have running process
        throw std::logic_error("CPU is idle");   // Throw required exception
    }
    
    if (contains_ZombieChild(CPU_PID)){  // Check for zombie child
        int zombiePID = get_ZombieChild(CPU_PID);  // Find one zombie child
        processes.erase(zombiePID); // Clean up zombie
        return; // Parent keeps CPU
    }

    processes[CPU_PID].wait = true;  // Parent enters waiting state
    CPU_PID = NO_PROCESS;  // Parent leaves CPU

    CPUSchedule();  // Run next available process
}

void SimOS::TimerInterrupt(){ // Must have running process
    if (CPU_PID == NO_PROCESS){
        throw std::logic_error("CPU is idle"); // Throw required exception
    }

    if (readyQueue.empty()){ // Nobody else waiting
        return; // Current process keeps CPU
    }

    readyQueue.push_back(CPU_PID); // Move current process to queue end
    CPU_PID = readyQueue.front(); // Select next process
    readyQueue.pop_front(); // Remove it from queue
}

void SimOS::DiskReadRequest(int diskNumber, std::string fileName){
    if (CPU_PID == NO_PROCESS){ // Must have running process
        throw std::logic_error("CPU is idle"); // Throw required exception
    }

    confirmDiskNumber(diskNumber); // Verify disk exists

    FileReadRequest request; // Create request object
    request.PID = CPU_PID; // Store requesting PID
    request.fileName = fileName; // Store file name

    Disk& disk = disks[diskNumber];  // Reference selected disk

    if (disk.currJob.PID == NO_PROCESS){   // If disk is idle
        disk.currJob = request;  // Start request immediately
    }
    else{
        disk.queue.push_back(request);  // Otherwise join waiting queue
    }

    CPU_PID = NO_PROCESS; // Process leaves CPU for I/O
    CPUSchedule(); // Schedule another process
}

void SimOS::DiskJobCompleted(int diskNumber){ 
    confirmDiskNumber(diskNumber); // Make sure the requested file exists

    Disk& disk = disks[diskNumber]; // Reference the selected disk

    if (disk.currJob.PID == NO_PROCESS){ 
        return; // Nothing is currently running on this disk
    }

    readyQueue.push_back(disk.currJob.PID); // Finished process becomes ready to run again

    if (!disk.queue.empty()){ // If another request is waiting
        disk.currJob = disk.queue.front(); // Start the next disk request
        disk.queue.pop_front(); // Remove it from the waiting queue
    }
    else{
        disk.currJob = FileReadRequest{}; // Mark the disk as idle
    }

    CPUSchedule(); // Give CPU to a waiting process if CPU is idle
}

void SimOS::AccessMemoryAddress(unsigned long long address){
    if (CPU_PID == NO_PROCESS){ 
        throw std::logic_error("CPU is idle"); // Cannot access memory without a running process
    }

    unsigned long long pageNumber = address / pageSize_; // Convert logical address into a page number
    timeStamp++; // Update LRU timestamp

    int existingFrame = find_Frame(pageNumber, CPU_PID); // Check whether page is already loaded

    if (existingFrame != -1){
        memoryFrames[existingFrame].recentUsed = timeStamp; // Update LRU information
        return; // Nothing else needs to be done
    }

    int freeFrame = find_free_Frame(); // Look for an unused frame
    int frame_use; // Frame that will hold the page

    if (freeFrame != -1){
        frame_use = freeFrame; // Use the available free frame
    }
    else{
        frame_use = find_recent_Frame(); // Replace the least recently used frame
    }

    memoryFrames[frame_use].taken = true; // Mark frame as occupied
    memoryFrames[frame_use].pageNumber = pageNumber; // Store page number
    memoryFrames[frame_use].PID = CPU_PID; // Record owner of the page
    memoryFrames[frame_use].recentUsed = timeStamp; // Save newest access time
}

int SimOS::GetCPU(){
    return CPU_PID; // Return the PID currently using the CPU
}

std::deque<int> SimOS::GetReadyQueue(){
    return readyQueue; // Return a copy of the ready queue
}

MemoryUsage SimOS::GetMemory(){
    MemoryUsage usage; // Create vector to store memory usage information

    for (size_t i = 0; i < memoryFrames.size(); i++){ // Check every frame
        if (memoryFrames[i].taken){ // Only include occupied frames
            MemoryItem item; // Create a MemoryItem
            item.pageNumber = memoryFrames[i].pageNumber; // Store page number
            item.frameNumber = i; // Store frame number
            item.PID = memoryFrames[i].PID; // Store owning process
            usage.push_back(item); // Add to memory usage vector
        }
    }

    return usage; // Return all occupied frames
}

FileReadRequest SimOS::GetDisk(int diskNumber){
    confirmDiskNumber(diskNumber); // Verify disk number is valid
    return disks[diskNumber].currJob; // Return current job on the disk
}

std::deque<FileReadRequest>SimOS::GetDiskQueue(int diskNumber){
    confirmDiskNumber(diskNumber); // Verify disk number is valid
    return disks[diskNumber].queue; // Return waiting disk queue
}

// Helper functions 

void SimOS::CPUSchedule(){  
    if (CPU_PID == NO_PROCESS && !readyQueue.empty()){ // If CPU is idle and a process is ready
        CPU_PID = readyQueue.front(); // Dispatch the next process
        readyQueue.pop_front(); // Remove it from the ready queue
    }
}

void SimOS::remove_ReadyQueue(int pid){
    for (auto it = readyQueue.begin(); it != readyQueue.end(); it++){ // Search the ready queue
        if (*it == pid){ // Found the requested process
            readyQueue.erase(it); // Remove it from the queue
            return; // Stop searching
        }
    }
}

bool SimOS::contains_ZombieChild(int pid){ 
    for (int childPID : processes[pid].children){ // Check every child of the process
        if (processes[childPID].zombie){ // If a zombie child exists
            return true; // Report success
        }
    } 

    return false; // No zombie children found
}

int SimOS::get_ZombieChild(int pid){
    for (int childPID : processes[pid].children){ // Search through child processes
        if (processes[childPID].zombie){ // Return the first zombie child found
            return childPID;
        }
    }

    return NO_PROCESS; // No zombie child exists
}

void SimOS::remove_DiskQueues(int pid){
    for (Disk& disk : disks){ // Check every disk

        if (disk.currJob.PID == pid){ // Remove process if currently using the disk
            disk.currJob = FileReadRequest{};
        }

        for (auto it = disk.queue.begin(); it != disk.queue.end();){ // Search the waiting queue
            if (it->PID == pid){ // Remove matching disk request
                it = disk.queue.erase(it);
            }
            else{
                it++;
            }
        }
    }
}

void SimOS::releaseMemory(int pid){
    for (Frame& frame : memoryFrames){ // Check every frame in memory
        if (frame.taken && frame.PID == pid){ // Frame belongs to the process
            frame.taken = false; // Mark frame as available
            frame.PID = NO_PROCESS; // Clear the owner
        }
    }
}

void SimOS::terminateProcess(int pid){
    for (int childPID : processes[pid].children){ // Recursively terminate child processes
        terminateProcess(childPID);
    }

    remove_ReadyQueue(pid); // Remove process from the ready queue
    remove_DiskQueues(pid); // Remove process from any disk activity
    releaseMemory(pid); // Free memory owned by the process

    if (CPU_PID == pid){ // Clear CPU if this process is running
        CPU_PID = NO_PROCESS;
    }

    processes.erase(pid); // Remove process from the process table
}

void SimOS::confirmDiskNumber(int diskNumber) const{
    if (diskNumber < 0 || diskNumber >= static_cast<int>(disks.size())){ // Verify disk index is valid
        throw std::out_of_range("disk number doesn't exist");
    }
}

int SimOS::find_Frame(unsigned long long pageNumber, int pid){
    for (size_t i = 0;i < memoryFrames.size(); i++){ // Search all memory frames
        if (memoryFrames[i].taken && memoryFrames[i].pageNumber == pageNumber && memoryFrames[i].PID == pid){ // Matching page already exists
            return static_cast<int>(i);
        }
    }

    return -1; // Page not found in memory
}

int SimOS::find_free_Frame(){
    for (size_t i = 0; i < memoryFrames.size(); i++){ // Search for an available frame
        if (!memoryFrames[i].taken){
            return static_cast<int>(i); // Return the first free frame
        }
    }

    return -1; // No free frames available
}

int SimOS::find_recent_Frame(){
    int recentFrame = 0; // Assume first frame is the LRU frame
    unsigned long long smallestTime = memoryFrames[0].recentUsed;

    for (size_t i = 1; i < memoryFrames.size(); i++){ // Compare timestamps
        if (memoryFrames[i].taken && memoryFrames[i].recentUsed < smallestTime){ // Found an older access time
            smallestTime = memoryFrames[i].recentUsed;
            recentFrame = static_cast<int>(i);
        }
    }

    return recentFrame; // Return the least recently used frame
}




