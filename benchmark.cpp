#include "search.hpp"

#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>

static std::string make_text(std::size_t size, const std::string &pattern) {
    std::mt19937 random(42);
    std::string text(size, 'a');
    for (char &ch : text) {
        ch = static_cast<char>('a' + random() % 26);
    }

    const std::size_t stride = 4096;
    for (std::size_t i = stride / 2; i + pattern.size() <= text.size(); i += stride) {
        text.replace(i, pattern.size(), pattern);
    }
    return text;
}

static double median(std::vector<double> times) {
    std::sort(times.begin(), times.end());
    return times[times.size() / 2];
}

int main() {
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::duration<double, std::milli>;

    const std::size_t sizes[] = {64 * 1024, 1024 * 1024, 8 * 1024 * 1024, 32 * 1024 * 1024};
    const std::size_t thread_counts[] = {1, 2, 4, 8, 0};
    const std::string pattern = "abcde";
    const int runs = 5;

    std::cout << std::fixed << std::setprecision(3);
    for (std::size_t size : sizes) {
        const std::string text = make_text(size, pattern);
        const auto expected = sequential_search(text, pattern);
        std::cout << "\nРазмер текста " << size << " байт, совпадений "
                  << expected.size() << '\n';

        std::vector<double> sequential_times;
        for (int run = 0; run < runs; ++run) {
            const auto start = Clock::now();
            const auto result = sequential_search(text, pattern);
            const auto end = Clock::now();
            sequential_times.push_back(Milliseconds(end - start).count());
            if (result != expected) {
                std::cerr << "Результат последовательного поиска изменился\n";
                return 1;
            }
        }

        const double sequential_ms = median(sequential_times);
        std::cout << "Последовательно " << sequential_ms << " мс\n";

        for (std::size_t threads : thread_counts) {
            std::vector<double> parallel_times;
            const std::string mode = threads == 0 ? "авто" : std::to_string(threads);
            for (int run = 0; run < runs; ++run) {
                const auto start = Clock::now();
                const auto result = parallel_search_text(text, pattern, threads);
                const auto end = Clock::now();
                parallel_times.push_back(Milliseconds(end - start).count());
                if (result != expected) {
                    std::cerr << "Результаты поиска различаются. Режим " << mode << '\n';
                    return 1;
                }
            }

            const double parallel_ms = median(parallel_times);
            std::cout << "Потоков " << mode << " | " << parallel_ms << " мс";
            if (parallel_ms > 0) {
                std::cout << " | ускорение " << sequential_ms / parallel_ms << 'x';
            }
            std::cout << '\n';
        }
    }
}
