#pragma once

#include "BlockingQueue.h"
#include <string>
#include <thread>
#include <atomic>

extern std::mutex printMutex;

class TextProducer {
private:
    std::string inputFile;
    BlockingQueue<std::string>& queue;
    std::thread thread;
    std::atomic<bool> running{false};

    void run();

public:
    TextProducer(const std::string& inputFile, BlockingQueue<std::string>& queue);
    ~TextProducer();

    void start();
    void stop();
    void join();
    bool isRunning() const { return running.load(); }
};
