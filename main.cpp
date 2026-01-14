#include <iostream>
#include <fstream>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <map>
#include <csignal>
#include <chrono>

// Exit flag
bool exitFlag = false;

// Thread-safe queue
std::queue<std::string> logQueue;
std::mutex mtx;
std::condition_variable cv;

// Handle Ctrl+C
void signalHandler(int) {
    std::cout << "\nStopping program...\n";
    exitFlag = true;
    cv.notify_all();
}

// Thread 1: Read logs
void logReader() {
    std::ifstream file("logs/app.log");

    if (!file.is_open()) {
        std::cerr << "Error: Cannot open logs/app.log\n";
        exitFlag = true;
        return;
    }

    std::string line;
    while (!exitFlag) {
        while (std::getline(file, line)) {
            std::lock_guard<std::mutex> lock(mtx);
            logQueue.push(line);
            cv.notify_one();
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

// Thread 2: Process logs
void logProcessor() {
    std::map<std::string, int> logCount;
    std::ofstream errorFile("logs/error.log", std::ios::app);

    auto lastReport = std::chrono::steady_clock::now();

    while (!exitFlag) {
        std::unique_lock<std::mutex> lock(mtx);
        cv.wait(lock, [] { return !logQueue.empty() || exitFlag; });

        while (!logQueue.empty()) {
            std::string log = logQueue.front();
            logQueue.pop();
            lock.unlock();

            if (log.find("INFO") != std::string::npos)
                logCount["INFO"]++;
            else if (log.find("WARNING") != std::string::npos)
                logCount["WARNING"]++;
            else if (log.find("ERROR") != std::string::npos) {
                logCount["ERROR"]++;
                errorFile << log << std::endl;
            }
            else if (log.find("DEBUG") != std::string::npos)
                logCount["DEBUG"]++;
            else
                std::cerr << "Invalid log format: " << log << std::endl;

            lock.lock();
        }

        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::seconds>(now - lastReport).count() >= 10) {
            std::cout << "\n--- LOG SUMMARY ---\n";
            for (auto &p : logCount)
                std::cout << p.first << ": " << p.second << "\n";
            std::cout << "------------------\n";
            lastReport = now;
        }
    }
}

int main() {
    signal(SIGINT, signalHandler);

    std::thread t1(logReader);
    std::thread t2(logProcessor);

    t1.join();
    t2.join();

    std::cout << "Exited cleanly.\n";
    return 0;
}
