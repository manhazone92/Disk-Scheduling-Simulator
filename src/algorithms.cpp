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
DiskResult scan(const DiskInput& input, bool moveRight) {
    DiskResult result;
    int current = input.headPosition;
    std::vector<int> left, right;

    for (int request : input.requests) {
        if (request < current) left.push_back(request);
        else right.push_back(request);
    }
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());

    if (moveRight) {
        for (int request : right) {
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
        result.totalMovement += (input.diskSize - 1) - current;
        current = input.diskSize - 1;
        for (int i = static_cast<int>(left.size()) - 1; i >= 0; --i) {
                int request = left[static_cast<std::size_t>(i)];
                result.totalMovement += std::abs(request - current);
                result.serviceOrder.push_back(request);
                current = request;
        }
    } else {
        for (int i = static_cast<int>(left.size()) - 1; i >= 0; --i) {
            int request = left[static_cast<std::size_t>(i)];
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
        result.totalMovement += current;
        current = 0;
        for (int request : right) {
                result.totalMovement += std::abs(request - current);
                result.serviceOrder.push_back(request);
                current = request;
        }
    }

    finishResult(result, input);
    return result;
}

DiskResult cscan(const DiskInput& input, bool moveRight) {
    DiskResult result;
    int current = input.headPosition;
    std::vector<int> left, right;

    for (int request : input.requests) {
        if (request < current) left.push_back(request);
        else right.push_back(request);
    }
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());

    if (moveRight) {
        for (int request : right) {
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
        // Documented rule: go to the last cylinder and wrap to zero only
        // when requests remain on the opposite side. Count the wrap distance.
        if (!left.empty()) {
            result.totalMovement += (input.diskSize - 1) - current;
            current = input.diskSize - 1;
            result.totalMovement += current;
            current = 0;
            for (int request : left) {
                result.totalMovement += std::abs(request - current);
                result.serviceOrder.push_back(request);
                current = request;
            }
        }
    } else {
        for (int i = static_cast<int>(left.size()) - 1; i >= 0; --i) {
            int request = left[static_cast<std::size_t>(i)];
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
        if (!right.empty()) {
            result.totalMovement += current;
            current = 0;
            result.totalMovement += input.diskSize - 1;
            current = input.diskSize - 1;
            for (int i = static_cast<int>(right.size()) - 1; i >= 0; --i) {
                int request = right[static_cast<std::size_t>(i)];
                result.totalMovement += std::abs(request - current);
                result.serviceOrder.push_back(request);
                current = request;
            }
        }
    }

    finishResult(result, input);
    return result;
}


DiskResult look(const DiskInput& input, bool moveRight) {
    DiskResult result;
    int current = input.headPosition;
    std::vector<int> left, right;

    for (int request : input.requests) {
        if (request < current) left.push_back(request);
        else right.push_back(request);
    }
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());

    if (moveRight) {
        for (int request : right) {
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
        for (int i = static_cast<int>(left.size()) - 1; i >= 0; --i) {
            int request = left[static_cast<std::size_t>(i)];
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
    } else {
        for (int i = static_cast<int>(left.size()) - 1; i >= 0; --i) {
            int request = left[static_cast<std::size_t>(i)];
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
        for (int request : right) {
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
    }

    finishResult(result, input);
    return result;
}

DiskResult clook(const DiskInput& input, bool moveRight) {
    DiskResult result;
    int current = input.headPosition;
    std::vector<int> left, right;

    for (int request : input.requests) {
        if (request < current) left.push_back(request);
        else right.push_back(request);
    }
    std::sort(left.begin(), left.end());
    std::sort(right.begin(), right.end());

    if (moveRight) {
        for (int request : right) {
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
        if (!left.empty()) {
            int jumpTarget = left.front();
            result.totalMovement += std::abs(jumpTarget - current);
            current = jumpTarget;
            for (int request : left) {
                result.totalMovement += std::abs(request - current);
                result.serviceOrder.push_back(request);
                current = request;
            }
        }
    } else {
        for (int i = static_cast<int>(left.size()) - 1; i >= 0; --i) {
            int request = left[static_cast<std::size_t>(i)];
            result.totalMovement += std::abs(request - current);
            result.serviceOrder.push_back(request);
            current = request;
        }
        if (!right.empty()) {
            int jumpTarget = right.back();
            result.totalMovement += std::abs(jumpTarget - current);
            current = jumpTarget;
            for (int i = static_cast<int>(right.size()) - 1; i >= 0; --i) {
                int request = right[static_cast<std::size_t>(i)];
                result.totalMovement += std::abs(request - current);
                result.serviceOrder.push_back(request);
                current = request;
            }
        }
    }

    finishResult(result, input);
    return result;
}

