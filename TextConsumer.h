#pragma once

#include "BlockingQueue.h"
#include "ContactProcessor.h"
#include <thread>
#include <atomic>

extern std::atomic<bool> stopRequested;
extern std::mutex printMutex;

class TextConsumer {
private:
    int id;
    BlockingQueue<std::string>& inputQueue;
    BlockingQueue<std::pair<char, Contact>>& resultQueue;
    std::thread worker;
    std::atomic<bool> running{false};
    std::atomic<int> processed{0};

    void run();

public:
    TextConsumer(int id, BlockingQueue<std::string>& inQ, BlockingQueue<std::pair<char, Contact>>& outQ);
    ~TextConsumer();

    void start();
    void join();

    int getId() const { 
        return id; 
    }
    int getProcessedCount() const {
         return processed.load();
    }
};
