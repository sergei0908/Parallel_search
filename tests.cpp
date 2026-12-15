#include <iostream>
#include <string>
#include <cstdlib>

#include "search.hpp"

using namespace std;

static int failed = 0;

static void check(const string &name, const vector<size_t> &actual, const vector<size_t> expected)
{
    if (actual == expected)
    {
        cout << "[OK] " << name << "\n";
    }
    else
    {
        cout << "[FAIL] " << name << "\n";
        ++failed;
    }
}

static void test_basic()
{
    vector<string> data = {"apple", "banana", "cherry", "pineapple"};
    check("поиск в нескольких строках", sequential_search(data, "apple"), {0, 3});
}

static void test_empty_array()
{
    vector<string> data;
    check("пустой массив", sequential_search(data, "abc"), {});
}

static void test_empty_pattern()
{
    vector<string> data = {"a", "", "xyz"};
    check("пустая подстрока", sequential_search(data, ""), {0, 1, 2});
}

static void test_no_matches()
{
    vector<string> data = {"cat", "dog", "bird"};
    check("нет совпадений", sequential_search(data, "fish"), {});
}

static void test_multiple_occurrences()
{
    vector<string> data = {"abababab", "xyz", "aab"};
    check("несколько вхождений в одной строке", sequential_search(data, "ab"), {0, 2});
}

static void test_pattern_longer_than_string()
{
    vector<string> data = {"ab", "abc", "abcdef"};
    check("подстрока длиннее строки", sequential_search(data, "abcd"), {2});
}

static vector<string> make_data(size_t count, unsigned seed)
{
    srand(seed);
    const string alphabet = "abc";
    const size_t max_len = 30;
    vector<string> result;
    result.reserve(count);
    for (size_t i = 0; i < count; ++i)
    {
        size_t len = static_cast<size_t>(rand()) % (max_len + 1);
        string s;
        for (size_t j = 0; j < len; ++j)
        {
            s += alphabet[rand() % alphabet.size()];
        }
        result.push_back(s);
    }
    return result;
}

static void compare(const vector<string> &data, const string &pattern, size_t threads)
{
    vector<size_t> sequential_result = sequential_search(data, pattern);
    vector<size_t> parallel_result = parallel_search(data, pattern, threads);
    string name = " Размер массива: " + to_string(data.size()) + " Подстрока: " + pattern + " Число потоков: " + to_string(threads);
    check(name, parallel_result, sequential_result);
}

int main()
{
    std::vector<std::size_t> sizes = {0, 1, 7, 100, 10000, 10001};
    std::vector<std::size_t> threads = {1, 2, 4, 8};
    std::vector<std::string> patterns = {"", "a", "ab", "abc", "zzz"};

    test_basic();
    test_empty_array();
    test_empty_pattern();
    test_no_matches();
    test_multiple_occurrences();
    test_pattern_longer_than_string();
    for (const auto &size : sizes)
    {
        vector<string> data = make_data(size, 42);
        for (const auto &thread_count : threads)
        {
            for (const auto &pattern : patterns)
            {
                compare(data, pattern, thread_count);
            }
        }
    }

    std::cout << (failed == 0 ? "Все тесты пройдены\n" : "Есть упавшие тесты\n");

    return failed == 0 ? 0 : 1;
}