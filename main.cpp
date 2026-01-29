#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <memory>
#include <csignal>
#include <atomic>
#include <cstdlib>
#include <mutex>
#include "BlockingQueue.h"
#include "ContactProcessor.h"
#include "TextProducer.h"
#include "TextConsumer.h"

std::atomic<bool> stopRequested{false};
std::mutex printMutex;

void signalHandler(int signal) {
    if (signal == SIGINT) {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cout << "\n[Main] Получен сигнал Ctrl+C. Выполняется корректное завершение...\n";
        stopRequested = true;
    }
}

int main(int argc, char* argv[]) {
    std::signal(SIGINT, signalHandler);

    if (argc != 4) {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cerr << "Использование: " << argv[0] << " <входной_файл> <выходной_файл> <число_consumer>\n";
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = argv[2];
    int numConsumers = std::atoi(argv[3]);

    BlockingQueue<std::string> inputQueue;
    BlockingQueue<std::pair<char, Contact>> resultQueue;

    TextProducer producer(inputFile, inputQueue);
    std::vector<std::unique_ptr<TextConsumer>> consumers;

    for (int i = 0; i < numConsumers; ++i) {
        consumers.push_back(std::make_unique<TextConsumer>(i + 1, inputQueue, resultQueue));
    }

    producer.start();
    for (auto& c : consumers) {
        c->start();
    }

    producer.join();
    inputQueue.close();

    for (auto& c : consumers) {
        c->join();
    }

    resultQueue.close();

    if (!stopRequested) {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cout << "Программа завершила работу\n";
    }

    std::unordered_map<char, std::vector<Contact>> finalResults;
    while (auto resultOpt = resultQueue.pop()) {
        auto [letter, contact] = resultOpt.value();
        finalResults[letter].push_back(contact);
    }

    std::ofstream fout(outputFile);
    if (!fout.is_open()) {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cerr << "Не удалось открыть выходной файл: " << outputFile << "\n";
        return 1;
    }

    std::vector<char> keys;
    for (const auto& kv : finalResults) keys.push_back(kv.first);
    std::sort(keys.begin(), keys.end());

    for (char letter : keys) {
        fout << "=== " << letter << " ===\n";

        auto& contacts = finalResults[letter];
        std::sort(contacts.begin(), contacts.end(), [](const Contact& a, const Contact& b) {
            return a.surname < b.surname;
        });

        for (const auto& contact : contacts) {
            fout << contact.surname << ";"
                 << contact.name << ";"
                 << contact.patronymic << ";"
                 << contact.phone << "\n";
        }
        fout << "\n";
    }
    fout.close();

    {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cout << "\n=== СТАТИСТИКА ===\n";
        int total = 0;
        for (const auto& consumer : consumers) {
            int count = consumer->getProcessedCount();
            std::cout << "Consumer #" << consumer->getId() << ": " << count << " tasks\n";
            total += count;
        }
        std::cout << "Всего обработано контактов: " << total << "\n";
        std::cout << "Результат записан в: " << outputFile << "\n";

        if (stopRequested) {
            std::cout << "Обработка прервана пользователем.\n";
        }
    }

    return 0;
}

