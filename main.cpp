#include <algorithm>
#include <iomanip>
#include <iostream>
#include <queue>
#include <stdexcept>
#include <string>
#include <vector>

struct Process {
    int id;
    int arrival;
    int burst;
};

struct Result {
    int id;
    int arrival;
    int finish;
};

void printResults(const std::vector<Result>& results) {
    std::cout << "PID  Arrival  Finish  Turnaround\n";
    for (const auto& result : results) {
        std::cout << std::setw(3) << result.id << std::setw(9) << result.arrival
                  << std::setw(8) << result.finish << std::setw(11)
                  << result.finish - result.arrival << '\n';
    }
}

std::vector<Process> sampleProcesses() {
    return {{1, 0, 5}, {2, 1, 3}, {3, 2, 8}, {4, 3, 2}};
}

std::vector<Result> schedule(const std::string& algorithm, int quantum) {
    auto processes = sampleProcesses();
    std::vector<Result> results;
    if (algorithm == "fcfs" || algorithm == "sjf") {
        std::stable_sort(processes.begin(), processes.end(), [&](const Process& a, const Process& b) {
            if (algorithm == "sjf" && a.arrival == b.arrival && a.burst != b.burst)
                return a.burst < b.burst;
            return a.arrival < b.arrival;
        });
        int time = 0;
        std::vector<bool> complete(processes.size(), false);
        for (std::size_t done = 0; done < processes.size(); ++done) {
            std::size_t chosen = processes.size();
            for (std::size_t i = 0; i < processes.size(); ++i) {
                if (!complete[i] && processes[i].arrival <= time &&
                    (chosen == processes.size() ||
                     (algorithm == "sjf" && processes[i].burst < processes[chosen].burst))) {
                    chosen = i;
                }
            }
            if (chosen == processes.size()) {
                time = std::min_element(processes.begin(), processes.end(),
                    [&](const Process& a, const Process& b) {
                        const int aa = a.arrival > time ? a.arrival : 1000000;
                        const int bb = b.arrival > time ? b.arrival : 1000000;
                        return aa < bb;
                    })->arrival;
                --done;
                continue;
            }
            const auto& p = processes[chosen];
            time += p.burst;
            complete[chosen] = true;
            results.push_back({p.id, p.arrival, time});
        }
        std::sort(results.begin(), results.end(), [](const Result& a, const Result& b) { return a.id < b.id; });
        return results;
    }

    std::vector<int> remaining;
    for (const auto& p : processes) remaining.push_back(p.burst);
    std::queue<std::size_t> ready;
    std::vector<bool> queued(processes.size(), false);
    int time = 0;
    std::size_t completed = 0;
    while (completed < processes.size()) {
        for (std::size_t i = 0; i < processes.size(); ++i) {
            if (!queued[i] && processes[i].arrival <= time) {
                ready.push(i);
                queued[i] = true;
            }
        }
        if (ready.empty()) {
            ++time;
            continue;
        }
        const auto i = ready.front();
        ready.pop();
        const int run = std::min(quantum, remaining[i]);
        time += run;
        remaining[i] -= run;
        for (std::size_t j = 0; j < processes.size(); ++j) {
            if (!queued[j] && processes[j].arrival <= time) {
                ready.push(j);
                queued[j] = true;
            }
        }
        if (remaining[i] > 0) ready.push(i);
        else {
            results.push_back({processes[i].id, processes[i].arrival, time});
            ++completed;
        }
    }
    std::sort(results.begin(), results.end(), [](const Result& a, const Result& b) { return a.id < b.id; });
    return results;
}

int pageFaults(const std::vector<int>& pages, int frames, bool lru) {
    std::vector<int> memory;
    std::vector<int> lastUsed;
    int faults = 0;
    for (std::size_t t = 0; t < pages.size(); ++t) {
        auto found = std::find(memory.begin(), memory.end(), pages[t]);
        if (found != memory.end()) {
            if (lru) lastUsed[static_cast<std::size_t>(found - memory.begin())] = static_cast<int>(t);
            continue;
        }
        ++faults;
        if (static_cast<int>(memory.size()) < frames) {
            memory.push_back(pages[t]);
            lastUsed.push_back(static_cast<int>(t));
        } else {
            auto victim = lru ? std::min_element(lastUsed.begin(), lastUsed.end()) : lastUsed.begin();
            const auto index = static_cast<std::size_t>(victim - lastUsed.begin());
            memory[index] = pages[t];
            lastUsed[index] = static_cast<int>(t);
        }
    }
    return faults;
}

int main(int argc, char* argv[]) {
    if (argc < 2 || std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h") {
        std::cout << "Usage: kernel-lab <fcfs|sjf|rr|fifo|lru> [quantum-or-frame-count]\n"
                     "Runs educational simulations on fixed, fictional input data.\n";
        return argc < 2 ? 0 : 0;
    }
    try {
        const std::string mode = argv[1];
        if (mode == "fcfs" || mode == "sjf" || mode == "rr") {
            int quantum = 2;
            if (argc > 2) quantum = std::stoi(argv[2]);
            if (mode == "rr" && quantum < 1) throw std::invalid_argument("quantum must be positive");
            std::cout << "Scheduling simulation: " << mode << "\n";
            printResults(schedule(mode, mode == "rr" ? quantum : 1));
        } else if (mode == "fifo" || mode == "lru") {
            int frames = 3;
            if (argc > 2) frames = std::stoi(argv[2]);
            if (frames < 1 || frames > 20) throw std::invalid_argument("frame count must be between 1 and 20");
            const std::vector<int> pages{7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2};
            std::cout << "Page replacement simulation: " << mode << "\n"
                      << "Frames: " << frames << "  Page faults: "
                      << pageFaults(pages, frames, mode == "lru") << '\n';
        } else {
            throw std::invalid_argument("unknown simulation: " + mode);
        }
    } catch (const std::exception& error) {
        std::cerr << "kernel-lab: " << error.what() << '\n';
        return 2;
    }
}
