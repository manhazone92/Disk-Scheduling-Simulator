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

bool validDynamicInput(int diskSize, int headPosition,
                       const std::vector<DynamicRequest>& requests) {
    if (diskSize <= 0 || headPosition < 0 || headPosition >= diskSize ||
        requests.empty() || requests.size() > 100000) {
        return false;
    }
    for (const DynamicRequest& request : requests) {
        if (request.cylinder < 0 || request.cylinder >= diskSize ||
            request.arrivalTime < 0) {
            return false;
        }
    }
    return true;
}

DynamicResult runDynamicScheduling(int diskSize, int headPosition,
                                   const std::vector<DynamicRequest>& requests,
                                   bool moveRight, SchedulingPolicy policy) {
    DynamicResult result;
    if (!validDynamicInput(diskSize, headPosition, requests)) return result;

    std::vector<bool> done(requests.size(), false);
    std::size_t completed = 0;
    int head = headPosition;
    bool directionRight = moveRight;
    long long currentTime = 0;

    auto moveHead = [&](int target) {
        long long distance = std::abs(static_cast<long long>(target) - head);
        result.totalMovement += distance;
        currentTime += distance;
        head = target;
    };

    while (completed < requests.size()) {
        std::vector<std::size_t> pending;
        for (std::size_t i = 0; i < requests.size(); ++i) {
            if (!done[i] && requests[i].arrivalTime <= currentTime)
                pending.push_back(i);
        }

        if (pending.empty()) {
            int nextArrival = std::numeric_limits<int>::max();
            for (std::size_t i = 0; i < requests.size(); ++i) {
                if (!done[i]) nextArrival = std::min(nextArrival, requests[i].arrivalTime);
            }
            currentTime = std::max(currentTime, static_cast<long long>(nextArrival));
            continue;
        }

        std::size_t chosen = requests.size();

        if (policy == SchedulingPolicy::FCFS) {
            chosen = *std::min_element(pending.begin(), pending.end(),
                [&](std::size_t lhs, std::size_t rhs) {
                    if (requests[lhs].arrivalTime != requests[rhs].arrivalTime)
                        return requests[lhs].arrivalTime < requests[rhs].arrivalTime;
                    return lhs < rhs;
                });
        } else if (policy == SchedulingPolicy::SSTF) {
            chosen = *std::min_element(pending.begin(), pending.end(),
                [&](std::size_t lhs, std::size_t rhs) {
                    long long dl = std::abs(static_cast<long long>(requests[lhs].cylinder) - head);
                    long long dr = std::abs(static_cast<long long>(requests[rhs].cylinder) - head);
                    if (dl != dr) return dl < dr;
                    if (requests[lhs].arrivalTime != requests[rhs].arrivalTime)
                        return requests[lhs].arrivalTime < requests[rhs].arrivalTime;
                    return lhs < rhs;
                });
        } else {
            std::vector<std::size_t> inDirection;
            for (std::size_t index : pending) {
                int cylinder = requests[index].cylinder;
                if ((directionRight && cylinder >= head) ||
                    (!directionRight && cylinder <= head)) {
                    inDirection.push_back(index);
                }
            }

            if (!inDirection.empty()) {
                chosen = *std::min_element(inDirection.begin(), inDirection.end(),
                    [&](std::size_t lhs, std::size_t rhs) {
                        if (requests[lhs].cylinder != requests[rhs].cylinder) {
                            return directionRight
                                ? requests[lhs].cylinder < requests[rhs].cylinder
                                : requests[lhs].cylinder > requests[rhs].cylinder;
                        }
                        if (requests[lhs].arrivalTime != requests[rhs].arrivalTime)
                            return requests[lhs].arrivalTime < requests[rhs].arrivalTime;
                        return lhs < rhs;
                    });
            } else {
                bool hasOpposite = !pending.empty();
                if (!hasOpposite) continue;

                if (policy == SchedulingPolicy::SCAN) {
                    moveHead(directionRight ? diskSize - 1 : 0);
                    directionRight = !directionRight;
                    continue;
                }
                if (policy == SchedulingPolicy::CSCAN) {
                    moveHead(directionRight ? diskSize - 1 : 0);
                    moveHead(directionRight ? 0 : diskSize - 1);
                    continue;
                }
                if (policy == SchedulingPolicy::LOOK) {
                    directionRight = !directionRight;
                    continue;
                }

                // C-LOOK wraps directly to the furthest pending request
                // on the opposite side, then continues in the same direction.
                chosen = *std::min_element(pending.begin(), pending.end(),
                    [&](std::size_t lhs, std::size_t rhs) {
                        if (requests[lhs].cylinder != requests[rhs].cylinder) {
                            return directionRight
                                ? requests[lhs].cylinder < requests[rhs].cylinder
                                : requests[lhs].cylinder > requests[rhs].cylinder;
                        }
                        if (requests[lhs].arrivalTime != requests[rhs].arrivalTime)
                            return requests[lhs].arrivalTime < requests[rhs].arrivalTime;
                        return lhs < rhs;
                    });
            }
        }

        if (chosen == requests.size()) break;
        long long serviceStartTime = currentTime;
        moveHead(requests[chosen].cylinder);
        result.serviceOrder.push_back(requests[chosen].cylinder);
        result.totalWaitingTime += serviceStartTime - requests[chosen].arrivalTime;
        done[chosen] = true;
        ++completed;
    }

    result.completionTime = currentTime;
    if (!requests.empty()) {
        result.averageWaitingTime =
            static_cast<double>(result.totalWaitingTime) / requests.size();
    }
    return result;
}

