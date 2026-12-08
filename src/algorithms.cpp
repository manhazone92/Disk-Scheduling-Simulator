#include "algorithms.h"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <limits>

bool validInput(const DiskInput& input) {
    if (input.diskSize <= 0 || input.headPosition < 0 ||
        input.headPosition >= input.diskSize || input.requests.empty()) {
        return false;
    }
    for (int request : input.requests) {
        if (request < 0 || request >= input.diskSize) return false;
    }
    return true;
}

static void finishResult(DiskResult& result, const DiskInput& input) {
    if (!input.requests.empty()) {
        result.averageSeekDistance =
            static_cast<double>(result.totalMovement) / input.requests.size();
    }
}

DiskResult fcfs(const DiskInput& input) {
    DiskResult result;
    int current = input.headPosition;
    for (int request : input.requests) {
        result.totalMovement += std::abs(request - current);
        result.serviceOrder.push_back(request);
        current = request;
    }
    finishResult(result, input);
    return result;
}

DiskResult sstf(const DiskInput& input) {
    DiskResult result;
    int current = input.headPosition;
    std::vector<bool> done(input.requests.size(), false);

    for (std::size_t count = 0; count < input.requests.size(); ++count) {
        int bestIndex = -1;
        int bestDistance = std::numeric_limits<int>::max();

        for (std::size_t j = 0; j < input.requests.size(); ++j) {
            if (done[j]) continue;
            int distance = std::abs(input.requests[j] - current);
            if (distance < bestDistance) {
                bestDistance = distance;
                bestIndex = static_cast<int>(j);
            }
        }

        if (bestIndex < 0) break;
        int request = input.requests[static_cast<std::size_t>(bestIndex)];
        result.totalMovement += bestDistance;
        result.serviceOrder.push_back(request);
        done[static_cast<std::size_t>(bestIndex)] = true;
        current = request;
    }

    finishResult(result, input);
    return result;
}
