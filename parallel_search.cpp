#include "parallel_search.h"

#include <algorithm>
#include <thread>

using Indices = std::vector<std::size_t>;

static Indices search_text_part(const std::string &text, const std::string &needle,
                                std::size_t begin, std::size_t end) {
    Indices matches;
    auto current = text.cbegin() + begin;
    // [begin, end) задаёт начала совпадений, справа добавляем перекрытие
    const auto read_end = text.cbegin() + end + (needle.size() - 1);

    while (current < read_end) {
        const auto match = std::search(current, read_end, needle.cbegin(), needle.cend());
        if (match == read_end) {
            break;
        }
        matches.push_back(static_cast<std::size_t>(match - text.cbegin()));
        current = match + 1;
    }
    return matches;
}

static Indices run_threads(const std::string &text, const std::string &needle,
                           std::size_t size, std::size_t thread_count) {
    const std::size_t base_size = size / thread_count;
    const std::size_t remainder = size % thread_count;
    std::vector<Indices> results(thread_count);
    std::vector<std::thread> threads;
    threads.reserve(thread_count);

    // Запускаем все потоки
    std::size_t begin = 0;
    for (std::size_t i = 0; i < thread_count; ++i) {
        std::size_t end = begin + base_size;
        if (i < remainder) {
            ++end;
        }
        threads.emplace_back([&text, &needle, &results, i, begin, end] {
            results[i] = search_text_part(text, needle, begin, end);
        });
        begin = end;
    }

    for (auto &thread : threads) {
        thread.join();
    }

    Indices result;
    for (const auto &matches : results) {
        result.insert(result.end(), matches.begin(), matches.end());
    }
    return result;
}

std::vector<std::size_t> parallel_search_text(
    const std::string &text,
    const std::string &needle,
    std::size_t thread_count) {
    if (needle.empty() || needle.size() > text.size()) {
        return {};
    }

    const std::size_t positions = text.size() - needle.size() + 1;
    if (thread_count == 0) {
        const std::size_t available = std::thread::hardware_concurrency();
        const std::size_t useful = positions / (256 * 1024);
        thread_count = std::max<std::size_t>(1, std::min(available, useful));
    }

    thread_count = std::min(thread_count, positions);
    if (thread_count == 1) {
        return search_text_part(text, needle, 0, positions);
    }

    return run_threads(text, needle, positions, thread_count);
}
