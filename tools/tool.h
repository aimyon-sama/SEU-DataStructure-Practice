//
// Created by MSI16 on 25-10-31.
//

#ifndef TIMER_H
#define TIMER_H

#include <chrono>
#include <random>
#include <string>
#include <fstream>
#include <iostream>
#include <filesystem>

class tool {
public:
    template<typename Func, typename... Args>
    static void usedTime(const std::string& func_name, int iterations, Func&& func, Args&&... args) {
        std::forward<Func>(func)(std::forward<Args>(args)...);

        double total_time = 0.0;
        for (int i = 0; i < iterations; ++i) {
            auto start = std::chrono::high_resolution_clock::now();
            std::forward<Func>(func)(std::forward<Args>(args)...);
            auto end = std::chrono::high_resolution_clock::now();
            double duration = std::chrono::duration<double, std::milli>(end - start).count();
            total_time += duration;
        }

        std::cout << "=== Performance Analysis ===" << std::endl;
        std::cout << "Name: " << func_name << std::endl;
        std::cout << "Running Times: " << iterations << std::endl;
        std::cout << "Overall Time: " << total_time << " ms" << std::endl;
        std::cout << "Average Time: " << total_time / iterations << " ms" << std::endl;
    }

    static int print(const std::string& path) {
        std::ifstream ifs(path, std::ios::binary);
        if (!ifs.is_open()) {
            std::cerr << "Error opening file " << path << std::endl;
            return 0;
        }
        int val, cnt = 0;
        while (ifs.read(reinterpret_cast<char*>(&val), sizeof(val))) {
            std::cout << val << " ";
            cnt ++;
            if (cnt % 10 == 0) {
                std::cout << std::endl;
            }
        }
        std::cout << std::endl << cnt << std::endl;
        return cnt;
    }

    static void clearPath(const std::filesystem::path& path) {
        std::error_code ec;
        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            remove_all(entry.path(), ec);
            if (ec) {
                std::cerr << ec.message() << std::endl;
                ec.clear();
            }
        }
        // std::cout << "Path Cleared" << std::endl;
    }

    static bool generateFile(std::string inputPath, int valNum, int min = 1, int max = 100000) {
        std::ofstream output (inputPath, std::ios::binary);
        if (!output.is_open()) {
            std::cerr << "Error opening file " << inputPath << std::endl;
            return false;
        }
        auto rand = [](int l, int r) -> int {
            static std::random_device rd;
            static std::mt19937 gen(rd());
            std::uniform_int_distribution<int> dist(l, r);
            return dist(gen);
        };
        for (int i = 0; i < valNum; i++) {
            int val = rand(1, static_cast<int>(1e5));
            output.write(reinterpret_cast<char*>(&val), sizeof(int));
        }
        return true;
    }
};


#endif //TIMER_H
