#include "search.hpp"

#include <iostream>
#include <random>

static int failed = 0;

static void check(const std::string &name, const std::vector<std::size_t> &actual,
                  const std::vector<std::size_t> &expected) {
    if (actual == expected) {
        std::cout << "[OK] " << name << '\n';
    } else {
        std::cout << "[FAIL] " << name << '\n';
        ++failed;
    }
}

static void test_case(const std::string &name, const std::string &text,
                      const std::string &pattern, const std::vector<std::size_t> &expected) {
    check(name + " (последовательно)", sequential_search(text, pattern), expected);
    check(name + " (2 потока)", parallel_search_text(text, pattern, 2), expected);
}

int main() {
    test_case("несколько совпадений", "abc xyz abc", "abc", {0, 8});
    test_case("пустой текст", "", "abc", {});
    test_case("пустая подстрока", "abc", "", {});
    test_case("нет совпадений", "abc", "z", {});
    test_case("подстрока длиннее текста", "abc", "abcd", {});
    test_case("совпадение на стыке", "xxabcdyy", "abcd", {2});
    test_case("перекрывающиеся совпадения", "aaaaaa", "aaa", {0, 1, 2, 3});
    test_case("совпадение в конце", "xxabc", "abc", {2});
    test_case("подстрока длиной в один байт", "aba", "a", {0, 2});

    check("потоков больше, чем возможных начал",
          parallel_search_text("abc", "abc", 8), {0});

    std::string large_text(2 * 1024 * 1024, 'x');
    const std::size_t middle = large_text.size() / 2;
    large_text.replace(middle - 2, 4, "abcd");
    check("автовыбор потоков на большом тексте",
          parallel_search_text(large_text, "abcd"), {middle - 2});

    std::mt19937 random(42);
    const std::size_t sizes[] = {7, 100, 10000, 10001};
    const std::size_t thread_counts[] = {1, 2, 4, 8};
    for (std::size_t size : sizes) {
        std::string text(size, 'a');
        for (char &ch : text) {
            ch = static_cast<char>('a' + random() % 3);
        }

        for (const std::string pattern : {"a", "ab", "abc", "zzz"}) {
            const auto expected = sequential_search(text, pattern);
            for (std::size_t threads : thread_counts) {
                const std::string name = "байт " + std::to_string(size) +
                    ", подстрока " + pattern + ", потоков " + std::to_string(threads);
                check(name, parallel_search_text(text, pattern, threads), expected);
            }
        }
    }

    std::cout << (failed == 0 ? "Все тесты пройдены\n" : "Есть упавшие тесты\n");
    return failed == 0 ? 0 : 1;
}
