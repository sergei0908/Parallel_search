#pragma once

#include <cstddef>
#include <string>
#include <vector>

// Возвращает индексы строк, содержащих needle, в порядке входного массива.
// Пустая подстрока совпадает с каждой строкой. thread_count должен быть больше нуля.
std::vector<std::size_t> parallel_search(
    const std::vector<std::string>& lines,
    const std::string& needle,
    std::size_t thread_count);

// Возвращает отсортированные байтовые индексы всех вхождений в сплошном тексте.
// Для пустой подстроки возвращает пустой результат. 0 означает автовыбор числа потоков.
std::vector<std::size_t> parallel_search_text(
    const std::string& text,
    const std::string& needle,
    std::size_t thread_count = 0);
