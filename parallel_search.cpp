#include "parallel_search.h"

#include <algorithm>
#include <exception>
#include <numeric>
#include <stdexcept>
#include <thread>
#include <utility>

namespace
{

    using Indices = std::vector<std::size_t>;

    template <typename SearchRange>
    Indices search_ranges(std::size_t positions, std::size_t thread_count,
                          const SearchRange &search_range)
    {
        const std::size_t base_size = positions / thread_count;
        const std::size_t remainder = positions % thread_count;

        std::vector<Indices> partial_results(thread_count);
        std::vector<std::exception_ptr> worker_errors(thread_count);
        std::vector<std::thread> threads;
        threads.reserve(thread_count);

        std::size_t start = 0;
        try
        {
            for (std::size_t i = 0; i < thread_count; ++i)
            {
                const std::size_t count = base_size + (i < remainder ? 1 : 0);
                const std::size_t end = start + count;

                threads.emplace_back([&, i, start, end]
                                     {
                try {
                    search_range(start, end, partial_results[i]);
                } catch (...) {
                    worker_errors[i] = std::current_exception();
                } });

                start = end;
            }
        }
        catch (...)
        {
            for (auto &thread : threads)
            {
                thread.join();
            }
            throw;
        }

        for (auto &thread : threads)
        {
            thread.join();
        }
        for (const auto &error : worker_errors)
        {
            if (error)
            {
                std::rethrow_exception(error);
            }
        }

        if (thread_count == 1)
        {
            return std::move(partial_results.front());
        }
        const auto total_matches = std::accumulate(
            partial_results.begin(), partial_results.end(), std::size_t{0},
            [](std::size_t total, const Indices &matches)
            { return total + matches.size(); });
        Indices result;
        result.reserve(total_matches);
        for (const auto &matches : partial_results)
        {
            result.insert(result.end(), matches.begin(), matches.end());
        }
        return result;
    }

} // namespace

std::vector<std::size_t> parallel_search(
    const std::vector<std::string> &lines,
    const std::string &needle,
    std::size_t thread_count)
{
    if (thread_count == 0)
    {
        throw std::invalid_argument("thread_count must be positive");
    }
    if (lines.empty())
    {
        return {};
    }

    return search_ranges(lines.size(), std::min(thread_count, lines.size()),
                         [&](std::size_t begin, std::size_t end, Indices &matches)
                         {
                             for (std::size_t i = begin; i < end; ++i)
                             {
                                 if (lines[i].find(needle) != std::string::npos)
                                 {
                                     matches.push_back(i);
                                 }
                             }
                         });
}

std::vector<std::size_t> parallel_search_text(
    const std::string &text,
    const std::string &needle,
    std::size_t thread_count)
{
    if (needle.empty() || needle.size() > text.size())
    {
        return {};
    }

    const std::size_t overlap = needle.size() - 1;
    const std::size_t positions = text.size() - overlap;
    if (thread_count == 0)
    {
        constexpr std::size_t min_positions_per_thread = 256 * 1024;
        const auto available = std::max<std::size_t>(1, std::thread::hardware_concurrency());
        const auto useful = std::max<std::size_t>(1, positions / min_positions_per_thread);
        thread_count = std::min(available, useful);
    }
    else
    {
        thread_count = std::min(thread_count, positions);
    }

    const auto search_range = [&](std::size_t begin, std::size_t end, Indices &matches)
    {
        // Это самая дальняя граница чтения для начала в позиции end - 1.
        const auto read_end = text.cbegin() + (end + overlap);
        auto current = text.cbegin() + begin;
        for (;;)
        {
            const auto match = std::search(current, read_end, needle.cbegin(), needle.cend());
            if (match == read_end)
            {
                break;
            }
            matches.push_back(static_cast<std::size_t>(match - text.cbegin()));
            current = match + 1;
        }
    };

    if (thread_count == 1)
    {
        Indices result;
        search_range(0, positions, result);
        return result;
    }
    return search_ranges(positions, thread_count, search_range);
}
