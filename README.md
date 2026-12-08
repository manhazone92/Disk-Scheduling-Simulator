# TRIPLE TROUBLE
## Disk Scheduling Simulator with SVG Head-Movement Graph and Seek-Time Model

### Project description
TRIPLE TROUBLE is a C++17 terminal-based disk scheduling simulator. It demonstrates six algorithms, compares total head movement, estimates seek time, and exports a browser-viewable SVG graph.

### Algorithms
1. FCFS (First Come First Serve)
2. SSTF (Shortest Seek Time First)
3. SCAN
4. C-SCAN
5. LOOK
6. C-LOOK

### Features
- Manual input with validation
- Load sample or custom scenario files
- Save a scenario to a text file
- Uniform, clustered, and sequential random workloads
- Service order, total movement, and average seek distance
- Text head-path visualization
- SVG export to `output/head_movement.svg` (LOOK path)
- Comparison of all six algorithms
- Seek-time estimate using `seek = a + b * sqrt(distance)`
- SSTF starvation demonstration
- Dynamic request arrivals with arrival-time input for all six scheduling policies
- Dynamic-mode total/average waiting time, completion time, and box-style head-movement chart

### C-SCAN return-jump rule
C-SCAN services requests in one direction. If requests remain on the opposite side of the head, the head moves to the disk boundary, wraps to the other boundary, and then continues servicing requests. The boundary travel and wrap jump are both counted as head movement. If there are no requests on the opposite side, this implementation does not perform an unnecessary wrap.

### Seek-time model
For each movement between consecutive serviced requests, the simulator estimates:
`seek_time_ms = a + b * sqrt(distance)`
The default illustrative values are `a = 2.0 ms` and `b = 0.5 ms/sqrt(cylinder)`. The user can change these values at runtime. This is a simplified teaching model, not a hardware timing guarantee.

### SSD vs HDD note
Traditional HDDs have mechanical heads and moving platters, so seek distance and scheduling can significantly affect access time. SSDs have no moving read/write head; access latency is mainly electronic and flash-controller dependent. Therefore, classic cylinder-based disk scheduling is generally much less relevant to SSDs.

### Build and run
Requirements: Linux/WSL2, g++, and C++17.

```bash
make
./simulator
```

Or compile directly:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src/main.cpp src/algorithms.cpp -o simulator
```

### Menu
1. Manual input
2. Load sample scenario
3. Load scenario from file
4. Generate random workload
5. Save last scenario (saving is offered after each successful run)
6. SSTF starvation demonstration
7. Dynamic request simulation
8. Exit

After each successful run, the simulator writes the LOOK head-movement graph to `output/head_movement.svg`. Open that file in a web browser to view the graph. The program also asks whether to save the current scenario.

### Testing
Run:

```bash
make test
```

The automated suite contains 10 static workload checks, 3 static input-validation checks, and 7 dynamic scheduling/validation checks in `tests/test_algorithms.cpp`.

### Sample workload
- Disk size: 200
- Initial head: 50
- Requests: 82 170 43 140 24 16 190
- Direction: Right

Expected total head movement:
| Algorithm | Movement |
|---|---:|
| FCFS | 642 |
| SSTF | 208 |
| SCAN | 332 |
| C-SCAN | 391 |
| LOOK | 314 |
| C-LOOK | 341 |
### Dynamic request-arrival model
Dynamic mode accepts each request as a cylinder and a non-negative arrival time. The simulator advances its clock by the number of cylinders the head moves. If no request is waiting, it advances the clock to the next arrival. At each scheduling decision, requests that have arrived are added to the pending queue. FCFS, SSTF, SCAN, C-SCAN, LOOK, and C-LOOK are all supported. The output includes service order, total head movement, total and average waiting time, completion time, and a box-style head-movement chart.

This is a simplified event-based teaching model: a request that arrives while the head is moving is added at the next scheduling decision, rather than interrupting the current movement. Boundary travel and circular wrap movement are counted for SCAN and C-SCAN.

### Limitations
- Dynamic scheduling uses the event-based model described above; it does not interrupt an in-progress head movement when a new request arrives.
- The seek-time model is an educational approximation and does not represent exact hardware performance.
### Conclusion
The simulator provides a hands-on comparison of disk scheduling policies and illustrates how service order, head movement, and workload patterns influence performance.

## 7. Documented Test Cases

The following 10 test cases are documented to verify the correctness and reliability of the Disk Scheduling Simulator.

| Test ID | Test Case Name | Purpose |
|---|---|---|
| TC-01 | Sample Workload Test | Verify all six algorithms using the sample request queue. |
| TC-02 | Head Position at Zero | Check scheduling when the initial head position is 0. |
| TC-03 | Head Position at Maximum Cylinder | Verify behavior when the head starts at the maximum cylinder. |
| TC-04 | Single Request Test | Check scheduling with only one disk request. |
| TC-05 | Ascending Request Queue | Test requests arranged in ascending order. |
| TC-06 | Descending Request Queue | Test requests arranged in descending order. |
| TC-07 | Request at Initial Head Position | Verify behavior when a request matches the initial head position. |
| TC-08 | Invalid Input Validation | Check validation of invalid head positions and request values. |
| TC-09 | Dynamic FCFS Arrival and Waiting Time | Verify dynamic FCFS scheduling with request arrival times and waiting-time calculation. |
| TC-10 | All Six Dynamic Scheduling Policies | Verify that all six dynamic scheduling algorithms serve every request. |

### Test Execution Summary

- Total automated tests: 20
- Passed: 20
- Failed: 0
- Test result file: `tests/test_output.txt`
- Detailed test case documentation: `tests/test_cases.md`
- Automated test source: `tests/test_algorithms.cpp`
