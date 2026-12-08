#include "algorithms.h"
#include <iostream>
#include <string>

static int failures = 0;

static void check(const std::string& name, const DiskInput& in, bool right,
                  long long fc, long long ss, long long sc, long long cs,
                  long long lo, long long cl) {
    bool ok = fcfs(in).totalMovement == fc &&
              sstf(in).totalMovement == ss &&
              scan(in, right).totalMovement == sc &&
              cscan(in, right).totalMovement == cs &&
              look(in, right).totalMovement == lo &&
              clook(in, right).totalMovement == cl;
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << name << '\n';
    if (!ok) {
        ++failures;
        std::cout << "  Actual: " << fcfs(in).totalMovement << ' '
                  << sstf(in).totalMovement << ' ' << scan(in, right).totalMovement
                  << ' ' << cscan(in, right).totalMovement << ' '
                  << look(in, right).totalMovement << ' '
                  << clook(in, right).totalMovement << '\n';
    }
}

int main() {
    check("1. Sample workload", {200, 50, {82,170,43,140,24,16,190}}, true,
          642,208,332,391,314,341);
    check("2. Head at zero", {200, 0, {10,20,30}}, true,
          30,30,199,30,30,30);
    check("3. Head at maximum", {200, 199, {10,50,100}}, true,
          279,189,189,299,189,279);
    check("4. Single request", {200, 50, {80}}, true,
          30,30,149,30,30,30);
    check("5. Ascending requests", {200, 50, {60,70,80,90}}, true,
          40,40,149,40,40,40);
    check("6. Descending requests", {200, 150, {100,80,60,40}}, false,
          110,110,150,110,110,110);
    check("7. Request at initial head", {200, 50, {50,60,70}}, true,
          20,20,149,20,20,20);
    check("8. Larger disk", {500, 250, {10,100,200,300,400}}, true,
          630,630,738,948,540,730);
    check("9. Requests on both sides, left direction", {100, 50, {25,75}}, false,
          75,75,125,173,75,75);
    check("10. Requests on right side only", {200, 100, {110,120,130}}, true,
          30,30,99,30,30,30);

    DiskInput valid{200, 50, {10, 20, 30}};
    DiskInput badHead{200, 250, {10, 20}};
    DiskInput badRequest{200, 50, {10, 250}};
    std::cout << (validInput(valid) ? "[PASS] " : "[FAIL] ")
              << "11. Valid input check\n";
    std::cout << (!validInput(badHead) ? "[PASS] " : "[FAIL] ")
              << "12. Invalid head check\n";
    std::cout << (!validInput(badRequest) ? "[PASS] " : "[FAIL] ")
              << "13. Invalid request check\n";
    if (!validInput(valid) || validInput(badHead) || validInput(badRequest))
        ++failures;


    std::vector<DynamicRequest> dynamicRequests{{80, 0}, {20, 2}, {60, 5}};
    DynamicResult dynamicFcfs = runDynamicScheduling(
        100, 50, dynamicRequests, true, SchedulingPolicy::FCFS);
    bool dynamicFcfsOk = dynamicFcfs.totalMovement == 130 &&
        dynamicFcfs.serviceOrder == std::vector<int>({80, 20, 60}) &&
        dynamicFcfs.totalWaitingTime == 113;
    std::cout << (dynamicFcfsOk ? "[PASS] " : "[FAIL] ")
              << "14. Dynamic FCFS arrivals and waiting time\n";
    if (!dynamicFcfsOk) ++failures;

    DynamicResult dynamicSstf = runDynamicScheduling(
        100, 50, dynamicRequests, true, SchedulingPolicy::SSTF);
    bool dynamicSstfOk = dynamicSstf.totalMovement == 90 &&
        dynamicSstf.serviceOrder == std::vector<int>({80, 60, 20});
    std::cout << (dynamicSstfOk ? "[PASS] " : "[FAIL] ")
              << "15. Dynamic SSTF chooses nearest available request\n";
    if (!dynamicSstfOk) ++failures;

    std::vector<DynamicRequest> futureRequest{{80, 10}};
    DynamicResult futureResult = runDynamicScheduling(
        100, 50, futureRequest, true, SchedulingPolicy::FCFS);
    bool futureOk = futureResult.completionTime == 40 &&
        futureResult.totalMovement == 30 &&
        futureResult.totalWaitingTime == 0;
    std::cout << (futureOk ? "[PASS] " : "[FAIL] ")
              << "16. Dynamic scheduler waits for future arrivals\n";
    if (!futureOk) ++failures;

    bool dynamicValidationOk =
        validDynamicInput(100, 50, dynamicRequests) &&
        !validDynamicInput(100, 50, {{80, -1}}) &&
        !validDynamicInput(100, 100, dynamicRequests);
    std::cout << (dynamicValidationOk ? "[PASS] " : "[FAIL] ")
              << "17. Dynamic input validation\n";
    if (!dynamicValidationOk) ++failures;

    bool allPoliciesServeAll = true;
    const SchedulingPolicy policies[] = {
        SchedulingPolicy::FCFS, SchedulingPolicy::SSTF,
        SchedulingPolicy::SCAN, SchedulingPolicy::CSCAN,
        SchedulingPolicy::LOOK, SchedulingPolicy::CLOOK
    };
    for (SchedulingPolicy policy : policies) {
        DynamicResult result = runDynamicScheduling(
            100, 50, dynamicRequests, true, policy);
        if (result.serviceOrder.size() != dynamicRequests.size())
            allPoliciesServeAll = false;
    }
    std::cout << (allPoliciesServeAll ? "[PASS] " : "[FAIL] ")
              << "18. All six dynamic policies serve every request\n";
    if (!allPoliciesServeAll) ++failures;

    const long long expectedDynamicMovement[] = {130, 90, 128, 208, 90, 130};
    bool dynamicMovementOk = true;
    for (std::size_t i = 0; i < 6; ++i) {
        DynamicResult result = runDynamicScheduling(
            100, 50, dynamicRequests, true, policies[i]);
        if (result.totalMovement != expectedDynamicMovement[i])
            dynamicMovementOk = false;
    }
    std::cout << (dynamicMovementOk ? "[PASS] " : "[FAIL] ")
              << "19. Dynamic movement totals for all six policies\n";
    if (!dynamicMovementOk) ++failures;

    const long long expectedLeftMovement[] = {130, 90, 130, 228, 90, 90};
    bool dynamicLeftOk = true;
    for (std::size_t i = 0; i < 6; ++i) {
        DynamicResult result = runDynamicScheduling(
            100, 50, dynamicRequests, false, policies[i]);
        if (result.totalMovement != expectedLeftMovement[i])
            dynamicLeftOk = false;
    }
    std::cout << (dynamicLeftOk ? "[PASS] " : "[FAIL] ")
              << "20. Dynamic movement totals with initial left direction\n";
    if (!dynamicLeftOk) ++failures;

    std::cout << "\nFailures: " << failures << '\n';
    return failures == 0 ? 0 : 1;
}
