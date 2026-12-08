#ifndef ALGORITHMS_H
#define ALGORITHMS_H

#include <vector>
#include <string>

struct DiskInput {
    int diskSize = 0;
    int headPosition = 0;
    std::vector<int> requests;
};

struct DynamicRequest {
    int cylinder = 0;
    int arrivalTime = 0;
};

struct DynamicResult {
    std::vector<int> serviceOrder;
    long long totalMovement = 0;
    long long totalWaitingTime = 0;
    double averageWaitingTime = 0.0;
    long long completionTime = 0;
};

enum class SchedulingPolicy { FCFS, SSTF, SCAN, CSCAN, LOOK, CLOOK };

struct DiskResult {
    std::vector<int> serviceOrder;
    long long totalMovement = 0;
    double averageSeekDistance = 0.0;
};

bool validInput(const DiskInput& input);
DiskResult fcfs(const DiskInput& input);
DiskResult sstf(const DiskInput& input);
DiskResult scan(const DiskInput& input, bool moveRight);
DiskResult cscan(const DiskInput& input, bool moveRight);
DiskResult look(const DiskInput& input, bool moveRight);
DiskResult clook(const DiskInput& input, bool moveRight);
bool validDynamicInput(int diskSize, int headPosition,
                       const std::vector<DynamicRequest>& requests);
DynamicResult runDynamicScheduling(int diskSize, int headPosition,
                                   const std::vector<DynamicRequest>& requests,
                                   bool moveRight, SchedulingPolicy policy);

#endif

