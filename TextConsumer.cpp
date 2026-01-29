#include "TextConsumer.h"
#include <iostream>
#include <exception>
#include <mutex>

extern std::atomic<bool> stopRequested;
extern std::mutex printMutex;

TextConsumer::TextConsumer(int id, BlockingQueue<std::string>& inQ, BlockingQueue<std::pair<char, Contact>>& outQ)
    : id(id), inputQueue(inQ), resultQueue(outQ) {}

TextConsumer::~TextConsumer() {}

void TextConsumer::run() {
    running = true;
    while (running && !stopRequested) {
        auto lineOpt = inputQueue.pop();
        if (!lineOpt.has_value()) break;

        std::string line = std::move(lineOpt.value());
        if (line.empty()) continue;

        try {
            Contact contact = ContactProcessor::parseLine(line);

            if (!ContactProcessor::isValid(contact)) {
                std::lock_guard<std::mutex> lock(printMutex);
                std::cerr << "[Consumer #" << id << "] Пропущена некорректная строка: " << line << "\n";
                continue;
            }

            auto processedItem = ContactProcessor::process(contact);
            resultQueue.push(processedItem);
            processed++;

            {
                std::lock_guard<std::mutex> lock(printMutex);
                std::cout << "[Consumer #" << id << "] Обработано '" << contact.surname << "'\n";
            }

        } catch (const std::exception& e) {
            std::lock_guard<std::mutex> lock(printMutex);
            std::cerr << "[Consumer #" << id << "] Ошибка при обработке строки: " << line << " (" << e.what() << ")\n";
        }
    }
}

void TextConsumer::start() {
    worker = std::thread(&TextConsumer::run, this);
}

void TextConsumer::join() {
    if (worker.joinable()) {
        worker.join();
    }
}
