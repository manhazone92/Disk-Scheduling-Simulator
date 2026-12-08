# Triple Trouble – Disk Scheduling Simulator
## Documented Test Cases

**Project:** Triple Trouble – Disk Scheduling Simulator  
**Language:** C++17  
**Testing Method:** Automated Unit Testing  
**Total Documented Test Cases:** 10

---

### TC-01: Sample Workload Test

**Objective:** Verify the scheduling algorithms using the predefined sample workload.

**Input:**
- Disk Size: 200
- Initial Head: 50
- Request Queue: 82, 170, 43, 140, 24, 16, 190
- Direction: Right

**Expected Result:** All six scheduling algorithms should generate valid service orders and calculate head movement correctly.

**Actual Result:** All algorithms generated valid results.

**Status:** PASS

---

### TC-02: Head Position at Zero

**Objective:** Verify the simulator when the initial head position is at the first cylinder.

**Input:**
- Initial Head: 0
- Valid disk size and request queue.

**Expected Result:** The simulator should process valid requests without errors or negative head positions.

**Actual Result:** The test completed successfully.

**Status:** PASS

---

### TC-03: Head Position at Maximum Cylinder

**Objective:** Verify the simulator when the initial head is at the maximum valid cylinder.

**Input:**
- Initial Head: Maximum valid cylinder position.
- Valid request queue.

**Expected Result:** All requests should be processed without accessing invalid cylinder positions.

**Actual Result:** The test completed successfully.

**Status:** PASS

---

### TC-04: Single Request Test

**Objective:** Verify scheduling behavior when the request queue contains only one request.

**Input:**
- One valid disk request.
- Valid initial head position.

**Expected Result:** The single request should be serviced correctly and total movement should be calculated accurately.

**Actual Result:** The test completed successfully.

**Status:** PASS

---

### TC-05: Ascending Request Queue

**Objective:** Verify scheduling with requests arranged in ascending order.

**Input:**
- Request positions arranged from lower to higher cylinder numbers.

**Expected Result:** All valid requests should be serviced and movement calculations should be correct.

**Actual Result:** The test completed successfully.

**Status:** PASS

---

### TC-06: Descending Request Queue

**Objective:** Verify scheduling with requests arranged in descending order.

**Input:**
- Request positions arranged from higher to lower cylinder numbers.

**Expected Result:** All valid requests should be serviced and movement calculations should be correct.

**Actual Result:** The test completed successfully.

**Status:** PASS

---

### TC-07: Request at Initial Head Position

**Objective:** Verify the behavior when a request is located at the current head position.

**Input:**
- At least one request equal to the initial head position.

**Expected Result:** The request should be serviced with zero movement for that request.

**Actual Result:** The test completed successfully.

**Status:** PASS

---

### TC-08: Invalid Input Validation

**Objective:** Verify that invalid head positions and request values are rejected.

**Input:**
- Invalid head position or request position outside the valid disk range.

**Expected Result:** The validation system should reject invalid input.

**Actual Result:** Invalid input was correctly detected.

**Status:** PASS

---

### TC-09: Dynamic FCFS Arrival and Waiting Time

**Objective:** Verify dynamic FCFS scheduling with request arrival times.

**Input:**
- Disk Size: 50
- Initial Head: 10
- Request 1: Cylinder 40, Arrival Time 0
- Request 2: Cylinder 15, Arrival Time 5

**Expected Result:**
- Service Order: 40 → 15
- Total Head Movement: 55
- Total Waiting Time: 25
- Average Waiting Time: 12.50
- Completion Time: 55

**Actual Result:** The simulator produced the expected results.

**Status:** PASS

---

### TC-10: All Six Dynamic Scheduling Policies

**Objective:** Verify that all six dynamic scheduling algorithms can process every valid request.

**Input:**
- Valid disk size and initial head position.
- Multiple requests with valid arrival times.

**Expected Result:** FCFS, SSTF, SCAN, C-SCAN, LOOK, and C-LOOK should serve every valid request.

**Actual Result:** All six dynamic policies successfully served every request.

**Status:** PASS

---

## Overall Testing Summary

| Description | Result |
|---|---:|
| Total Documented Test Cases | 10 |
| Passed | 10 |
| Failed | 0 |

**Conclusion:** The documented test cases cover normal workloads, boundary conditions, input validation, and dynamic scheduling behavior. All ten selected cases passed during automated testing.

*Note: These ten cases are selected from the project's 20-test automated suite. The actual test output should be retained as supporting evidence.*

