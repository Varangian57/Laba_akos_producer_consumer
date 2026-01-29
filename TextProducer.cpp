#include "TextProducer.h"
#include <fstream>
#include <iostream>
#include <mutex>

extern std::mutex printMutex;

TextProducer::TextProducer(const std::string& inputFile, BlockingQueue<std::string>& queue)
    : inputFile(inputFile), queue(queue) {}

TextProducer::~TextProducer() {}

void TextProducer::run() {
    running = true;
    std::ifstream fin(inputFile);
    if (!fin.is_open()) {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cerr << "[Producer] Не удалось открыть входной файл: " << inputFile << "\n";
        running = false;
        return;
    }

    std::string line;
    while (std::getline(fin, line) && running) {
        if (!line.empty()) {
            queue.push(line);
        }
    }
    fin.close();
    {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cout << "[Producer] Завершено чтение файла.\n";
    }
    running = false;
}

void TextProducer::start() {
    thread = std::thread(&TextProducer::run, this);
}

void TextProducer::stop() {
    running = false;
}

void TextProducer::join() {
    if (thread.joinable()) {
        thread.join();
    }
}
