#include "algorithms.h"

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <utility>
#include <vector>

namespace fs = std::filesystem;

static int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) return std::numeric_limits<int>::min();
        try {
            std::size_t used = 0;
            int value = std::stoi(line, &used);
            if (used == line.size()) return value;
        } catch (...) {}
        std::cout << "Please enter a valid integer.\n";
    }
}

static double readDouble(const std::string& prompt, double fallback) {
    std::cout << prompt << " [" << fallback << "]: ";
    std::string line;
    if (!std::getline(std::cin, line) || line.empty()) return fallback;
    try {
        std::size_t used = 0;
        double value = std::stod(line, &used);
        if (used == line.size() && std::isfinite(value)) return value;
    } catch (...) {}
    std::cout << "Invalid value; using " << fallback << ".\n";
    return fallback;
}

static bool loadScenario(const std::string& path, DiskInput& input, int& direction) {
    std::ifstream file(path);
    if (!file) return false;
    int count = 0;
    if (!(file >> input.diskSize >> input.headPosition >> count) || count <= 0 || count > 100000)
        return false;
    input.requests.clear();
    for (int i = 0; i < count; ++i) {
        int request;
        if (!(file >> request)) return false;
        input.requests.push_back(request);
    }
    return static_cast<bool>(file >> direction) && validInput(input) &&
           (direction == 0 || direction == 1);
}

static bool saveScenario(const std::string& path, const DiskInput& input, int direction) {
    std::ofstream file(path);
    if (!file) return false;
    file << input.diskSize << '\n' << input.headPosition << '\n'
         << input.requests.size() << '\n';
    for (std::size_t i = 0; i < input.requests.size(); ++i)
        file << input.requests[i] << (i + 1 == input.requests.size() ? '\n' : ' ');
    file << direction << '\n';
    return static_cast<bool>(file);
}

static DiskInput manualInput(int& direction) {
    DiskInput input;
    input.diskSize = readInt("Enter disk size: ");
    input.headPosition = readInt("Enter initial head position: ");
    int count = readInt("Enter number of requests: ");
    if (count <= 0 || count > 100000) return input;

    std::cout << "Enter request queue (space-separated): ";
    input.requests.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        int request;
        while (!(std::cin >> request)) {
            if (std::cin.eof()) return input;
            std::cout << "Invalid number. Enter request " << (i + 1) << " again: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        input.requests.push_back(request);
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    direction = readInt("Direction (1=Right, 0=Left): ");
    return input;
}

static DiskInput randomWorkload(int& direction) {
    DiskInput input;
    input.diskSize = readInt("Disk size: ");
    int count = readInt("Number of requests: ");
    input.headPosition = readInt("Initial head position: ");
    if (input.diskSize <= 0 || count <= 0 || count > 100000) return input;

    std::cout << "1. Uniform\n2. Clustered\n3. Sequential\n";
    int type = readInt("Choose workload type: ");
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> uniform(0, input.diskSize - 1);

    if (type == 1) {
        for (int i = 0; i < count; ++i) input.requests.push_back(uniform(gen));
    } else if (type == 2) {
        double center = input.diskSize / 2.0;
        double sigma = std::max(1.0, input.diskSize / 15.0);
        std::normal_distribution<double> normal(center, sigma);
        for (int i = 0; i < count; ++i) {
            int value = static_cast<int>(std::round(normal(gen)));
            input.requests.push_back(std::clamp(value, 0, input.diskSize - 1));
        }
    } else if (type == 3) {
        int start = uniform(gen);
        int step = std::max(1, input.diskSize / std::max(1, count));
        for (int i = 0; i < count; ++i)
            input.requests.push_back((start + i * step) % input.diskSize);
    } else {
        std::cout << "Invalid workload type.\n";
        return input;
    }

    direction = readInt("Direction (1=Right, 0=Left): ");
    std::cout << "Generated requests: ";
    for (int value : input.requests) std::cout << value << ' ';
    std::cout << '\n';
    return input;
}

static double estimateSeekTime(const DiskResult& result, int start, double a, double b) {
    double total = 0.0;
    int current = start;
    for (int request : result.serviceOrder) {
        double distance = std::abs(request - current);
        total += a + b * std::sqrt(distance);
        current = request;
    }
    return total;
}



static void displayResult(const std::string& name, const DiskResult& result,
                          int head, double a, double b) {
    std::cout << "\n========== " << name << " ==========\n";
    std::cout << "Service Order: ";

    for (int request : result.serviceOrder)
        std::cout << request << ' ';

    std::cout << "\nTotal Movement: " << result.totalMovement
              << "\nAverage Seek Distance: " << result.averageSeekDistance
              << "\nEstimated Seek Time: "
              << estimateSeekTime(result, head, a, b) << " ms\n";

    // Box-style Gantt Chart
    std::cout << "\nGantt Chart (Head Movement):\n";

    std::vector<int> path{head};
    path.insert(path.end(), result.serviceOrder.begin(),
                result.serviceOrder.end());

    for (std::size_t i = 0; i < path.size(); ++i)
        std::cout << "+------+" << (i + 1 < path.size() ? "     " : "\n");

    for (std::size_t i = 0; i < path.size(); ++i) {
        std::cout << "| " << std::setw(3) << path[i] << "  |";
        if (i + 1 < path.size())
            std::cout << " --> ";
        else
            std::cout << '\n';
    }

    for (std::size_t i = 0; i < path.size(); ++i)
        std::cout << "+------+" << (i + 1 < path.size() ? "     " : "\n");
}

static std::vector<int> graphPath(const DiskResult& result, int head) {
    std::vector<int> path{head};
    path.insert(path.end(), result.serviceOrder.begin(), result.serviceOrder.end());
    return path;
}

static void displayGraph(const DiskResult& result, int head) {
    std::cout << "\nHead Movement Graph (LOOK):\n";
    std::vector<int> path = graphPath(result, head);
    for (std::size_t i = 0; i < path.size(); ++i)
        std::cout << (i ? " -> " : "") << path[i];
    std::cout << '\n';
}

static bool exportSvg(const DiskResult& result, const DiskInput& input,
                      const std::string& pathName) {
    fs::create_directories("output");
    std::ofstream out(pathName);
    if (!out) return false;

    const int width = 900, height = 420, left = 65, right = 30, top = 55, bottom = 65;
    const int plotW = width - left - right, plotH = height - top - bottom;
    std::vector<int> path = graphPath(result, input.headPosition);
    auto x = [&](int cylinder) {
        if (input.diskSize <= 1) return left;
        return left + static_cast<int>(
            (static_cast<double>(cylinder) / (input.diskSize - 1)) * plotW);
    };
    auto y = [&](std::size_t index) {
        if (path.size() <= 1) return top + plotH / 2;
        return top + static_cast<int>(
            (static_cast<double>(index) / (path.size() - 1)) * plotH);
    };

    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << width
        << "\" height=\"" << height << "\" viewBox=\"0 0 " << width << ' '
        << height << "\">\n";
    out << "<rect width=\"100%\" height=\"100%\" fill=\"white\"/>\n";
    out << "<text x=\"450\" y=\"28\" text-anchor=\"middle\" font-size=\"20\">"
        << "TRIPLE TROUBLE - LOOK Head Movement</text>\n";
    out << "<line x1=\"" << left << "\" y1=\"" << top + plotH
        << "\" x2=\"" << left + plotW << "\" y2=\"" << top + plotH
        << "\" stroke=\"black\"/>\n";
    out << "<polyline fill=\"none\" stroke=\"#1769aa\" stroke-width=\"3\" points=\"";
    for (std::size_t i = 0; i < path.size(); ++i) out << x(path[i]) << ',' << y(i) << ' ';
    out << "\"/>\n";
    for (std::size_t i = 0; i < path.size(); ++i) {
        out << "<circle cx=\"" << x(path[i]) << "\" cy=\"" << y(i)
            << "\" r=\"5\" fill=\"#d1495b\"/>\n";
        out << "<text x=\"" << x(path[i]) + 7 << "\" y=\"" << y(i) - 8
            << "\" font-size=\"12\">" << path[i] << "</text>\n";
    }
    out << "<text x=\"" << left << "\" y=\"" << height - 22
        << "\" font-size=\"12\">Cylinder 0</text>\n";
    out << "<text x=\"" << left + plotW << "\" y=\"" << height - 22
        << "\" text-anchor=\"end\" font-size=\"12\">Cylinder "
        << input.diskSize - 1 << "</text>\n</svg>\n";
    return static_cast<bool>(out);
}

static void runAll(const DiskInput& input, bool moveRight) {
    DiskResult r1 = fcfs(input), r2 = sstf(input), r3 = scan(input, moveRight);
    DiskResult r4 = cscan(input, moveRight), r5 = look(input, moveRight);
    DiskResult r6 = clook(input, moveRight);

    double a = readDouble("Seek model constant a (ms)", 2.0);
    double b = readDouble("Seek model constant b (ms/sqrt(cylinder))", 0.5);
    std::cout << std::fixed << std::setprecision(3);

    displayResult("FCFS", r1, input.headPosition, a, b);
    displayResult("SSTF", r2, input.headPosition, a, b);
    displayResult("SCAN", r3, input.headPosition, a, b);
    displayResult("C-SCAN", r4, input.headPosition, a, b);
    displayResult("LOOK", r5, input.headPosition, a, b);
    displayResult("C-LOOK", r6, input.headPosition, a, b);

    displayGraph(r5, input.headPosition);
    std::cout << "\n========== COMPARISON (TOTAL MOVEMENT) ==========\n"
              << "FCFS: " << r1.totalMovement << "\nSSTF: " << r2.totalMovement
              << "\nSCAN: " << r3.totalMovement << "\nC-SCAN: " << r4.totalMovement
              << "\nLOOK: " << r5.totalMovement << "\nC-LOOK: " << r6.totalMovement << '\n';

    if (exportSvg(r5, input, "output/head_movement.svg"))
        std::cout << "\nSVG graph saved: output/head_movement.svg\n";
    else
        std::cout << "\nCould not write SVG graph.\n";
}


static void displayDynamicResult(const std::string& name,
                                 const DynamicResult& result,
                                 int initialHead) {
    std::cout << "\n========== DYNAMIC " << name << " ==========\n";
    std::cout << "Service Order: ";
    for (int cylinder : result.serviceOrder) std::cout << cylinder << ' ';
    std::cout << "\nTotal Head Movement: " << result.totalMovement
              << "\nTotal Waiting Time: " << result.totalWaitingTime
              << "\nAverage Waiting Time: " << std::fixed << std::setprecision(2)
              << result.averageWaitingTime
              << "\nCompletion Time: " << result.completionTime << '\n';

    std::vector<int> path{initialHead};
    path.insert(path.end(), result.serviceOrder.begin(), result.serviceOrder.end());
    std::cout << "Gantt Chart (Head Movement):\n";
    for (std::size_t i = 0; i < path.size(); ++i)
        std::cout << "+------+" << (i + 1 < path.size() ? "     " : "\n");
    for (std::size_t i = 0; i < path.size(); ++i) {
        std::cout << "| " << std::setw(3) << path[i] << "  |";
        if (i + 1 < path.size()) std::cout << " --> ";
        else std::cout << '\n';
    }
    for (std::size_t i = 0; i < path.size(); ++i)
        std::cout << "+------+" << (i + 1 < path.size() ? "     " : "\n");
}

static void runDynamicMode() {
    int diskSize = readInt("Enter disk size: ");
    int head = readInt("Enter initial head position: ");
    int count = readInt("Enter number of dynamic requests: ");
    if (count <= 0 || count > 100000) {
        std::cout << "Invalid request count.\n";
        return;
    }

    std::vector<DynamicRequest> requests;
    requests.reserve(static_cast<std::size_t>(count));
    std::cout << "Enter each request as: cylinder arrival_time\n";
    for (int i = 0; i < count; ++i) {
        int cylinder = readInt("Request " + std::to_string(i + 1) + " cylinder: ");
        int arrival = readInt("Request " + std::to_string(i + 1) + " arrival time: ");
        requests.push_back({cylinder, arrival});
    }

    int direction = readInt("Initial direction (1=Right, 0=Left): ");
    if (!validDynamicInput(diskSize, head, requests) ||
        (direction != 0 && direction != 1)) {
        std::cout << "Invalid dynamic input. Check disk size, head, cylinders, arrival times and direction.\n";
        return;
    }

    std::cout << "\nDynamic request schedule:\n";
    for (std::size_t i = 0; i < requests.size(); ++i) {
        std::cout << "Request " << i + 1 << ": cylinder "
                  << requests[i].cylinder << ", arrives at time "
                  << requests[i].arrivalTime << '\n';
    }
    std::cout << "\nNote: Head movement consumes one time unit per cylinder. "
              << "Requests arriving during a movement are added at the next scheduling decision.\n";

    const bool right = direction == 1;
    DynamicResult fc = runDynamicScheduling(
        diskSize, head, requests, right, SchedulingPolicy::FCFS);
    DynamicResult ss = runDynamicScheduling(
        diskSize, head, requests, right, SchedulingPolicy::SSTF);
    DynamicResult sc = runDynamicScheduling(
        diskSize, head, requests, right, SchedulingPolicy::SCAN);
    DynamicResult cs = runDynamicScheduling(
        diskSize, head, requests, right, SchedulingPolicy::CSCAN);
    DynamicResult lo = runDynamicScheduling(
        diskSize, head, requests, right, SchedulingPolicy::LOOK);
    DynamicResult cl = runDynamicScheduling(
        diskSize, head, requests, right, SchedulingPolicy::CLOOK);

    displayDynamicResult("FCFS", fc, head);
    displayDynamicResult("SSTF", ss, head);
    displayDynamicResult("SCAN", sc, head);
    displayDynamicResult("C-SCAN", cs, head);
    displayDynamicResult("LOOK", lo, head);
    displayDynamicResult("C-LOOK", cl, head);

    std::cout << "\n========== DYNAMIC COMPARISON ==========\n"
              << "Algorithm    Total Movement    Average Waiting\n";
    const std::pair<std::string, DynamicResult> comparisons[] = {
        {"FCFS", fc}, {"SSTF", ss}, {"SCAN", sc},
        {"C-SCAN", cs}, {"LOOK", lo}, {"C-LOOK", cl}
    };
    for (const auto& item : comparisons) {
        std::cout << std::left << std::setw(12) << item.first
                  << std::right << std::setw(15) << item.second.totalMovement
                  << std::setw(19) << std::fixed << std::setprecision(2)
                  << item.second.averageWaitingTime << '\n';
    }
}

static void starvationDemo() {
    std::cout << "\nSSTF STARVATION DEMONSTRATION\n"
              << "A far request waits while new nearby requests keep arriving.\n";
    int head = 100;
    const int farRequest = 0;
    std::cout << "Initial head: " << head << ", pending far request: " << farRequest << '\n';
    for (int step = 1; step <= 10; ++step) {
        int arrivingNearRequest = std::min(199, head + 1);
        int chosen = (std::abs(farRequest - head) < std::abs(arrivingNearRequest - head))
                         ? farRequest : arrivingNearRequest;
        std::cout << "Step " << step << ": new request " << arrivingNearRequest
                  << ", SSTF serves " << chosen;
        if (chosen == farRequest) {
            std::cout << " (far request served)\n";
            return;
        }
        head = chosen;
        std::cout << "; far request " << farRequest << " still waiting\n";
    }
    std::cout << "Result: the far request remained unserved during this demonstration.\n"
              << "This illustrates possible starvation under continuous arrivals; it is not a proof that every workload starves.\n";
}

int main() {
    DiskInput lastInput;
    int lastDirection = 1;
    bool hasLastScenario = false;

    while (true) {
        std::cout << "\n==================================\n"
                  << "       TRIPLE TROUBLE\n"
                  << "   DISK SCHEDULING SIMULATOR\n"
                  << "==================================\n"
                  << "1. Manual Input\n"
                  << "2. Load Sample Scenario\n"
                  << "3. Load Scenario From File\n"
                  << "4. Generate Random Workload\n"
                  << "5. Save Last Scenario\n"
                  << "6. SSTF Starvation Demonstration\n"
                  << "7. Dynamic Request Simulation\n"
                  << "8. Exit\n";

        int choice = readInt("Enter choice: ");
        if (choice == 8 || choice == std::numeric_limits<int>::min()) {
            std::cout << "Thank you for using Triple Trouble!\n";
            break;
        }
        if (choice == 6) {
            starvationDemo();
            continue;
        }
        if (choice == 7) {
            runDynamicMode();
            continue;
        }

        DiskInput input;
        int direction = -1;
        bool ready = false;

        if (choice == 1) {
            input = manualInput(direction);
            ready = true;
        } else if (choice == 2) {
            ready = loadScenario("scenarios/sample.txt", input, direction);
            if (ready) std::cout << "Sample scenario loaded successfully.\n";
        } else if (choice == 3) {
            std::cout << "Scenario file path [scenarios/sample.txt]: ";
            std::string path;
            std::getline(std::cin, path);
            if (path.empty()) path = "scenarios/sample.txt";
            ready = loadScenario(path, input, direction);
            if (ready) std::cout << "Scenario loaded successfully.\n";
        } else if (choice == 4) {
            input = randomWorkload(direction);
            ready = true;
        } else if (choice == 5) {
            if (!hasLastScenario) {
                std::cout << "No previous scenario in this session. Run a scenario first.\\n";
                continue;
            }
            std::cout << "Enter output file [scenarios/my_scenario.txt]: ";
            std::string path;
            std::getline(std::cin, path);
            if (path.empty()) path = "scenarios/my_scenario.txt";
            if (saveScenario(path, lastInput, lastDirection))
                std::cout << "Scenario saved to " << path << '\n';
            else
                std::cout << "Could not save scenario.\\n";
            continue;
        } else {
            std::cout << "Invalid choice.\n";
            continue;
        }

        if (!ready || (direction != 0 && direction != 1) || !validInput(input)) {
            std::cout << "Invalid input or scenario data. Check disk size, head, requests and direction.\n";
            continue;
        }

        lastInput = input;
        lastDirection = direction;
        hasLastScenario = true;
        runAll(input, direction == 1);
        std::cout << "\nSave this scenario? (y/n): ";
        std::string answer;
        std::getline(std::cin, answer);
        if (answer == "y" || answer == "Y") {
            std::cout << "File path [scenarios/my_scenario.txt]: ";
            std::string path;
            std::getline(std::cin, path);
            if (path.empty()) path = "scenarios/my_scenario.txt";
            if (saveScenario(path, input, direction))
                std::cout << "Scenario saved to " << path << '\n';
            else
                std::cout << "Could not save scenario.\n";
        }
    }
    return 0;
}
