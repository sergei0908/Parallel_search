#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <algorithm>
#include <cstdlib>

#include "search.hpp"

using namespace std;
using namespace std::chrono;

//массив случайных строк
vector<string> make_data(int n, string pattern) {
    srand(42);
    vector<string> data;

    for (int i = 0; i < n; i++) {
        string s = "";
        for (int j = 0; j < 100; j++) {
            char c = 'a' + rand() % 26;
            s = s + c;
        }

        if (rand() % 20 == 0) {
            s = s + pattern;
        }

        data.push_back(s);
    }

    return data;
}

//находит медиану (среднее по порядку число)
double get_median(vector<double> times) {
    sort(times.begin(), times.end());
    return times[times.size() / 2];
}

int main() {
    int sizes[4] = {10000, 100000, 500000, 1000000};
    int threads[4] = {1, 2, 4, 8};

    string pattern = "abcde";
    int runs = 5;

    for (int i = 0; i < 4; i++) {
        int n = sizes[i];
        cout << "-----------------------------" << endl;
        cout << "Размер массива: " << n << endl;

        vector<string> data = make_data(n, pattern);

        //замер последовательного поиска
        vector<double> seq_times;
        vector<size_t> seq_res;

        for (int r = 0; r < runs; r++) {
            auto start = steady_clock::now();
            seq_res = sequential_search(data, pattern);
            auto end = steady_clock::now();

            double ms = duration<double, milli>(end - start).count();
            seq_times.push_back(ms);
        }

        double seq_median = get_median(seq_times);
        cout << "Последовательный: " << seq_median << " мс" << endl;

        //замер параллельного поиска (1, 2, 4, 8 потоков)
        for (int j = 0; j < 4; j++) {
            int t = threads[j];
            vector<double> par_times;
            vector<size_t> par_res;

            for (int r = 0; r < runs; r++) {
                auto start = steady_clock::now();
                par_res = parallel_search(data, pattern, t);
                auto end = steady_clock::now();

                double ms = duration<double, milli>(end - start).count();
                par_times.push_back(ms);
            }

            double par_median = get_median(par_times);
            double speedup = seq_median / par_median;

            cout << "Потоков " << t << ": " << par_median << " мс | ускорение: " << speedup << "x";

            if (par_res != seq_res) {
                cout << " (ОШИБКА: результаты не совпали!)";
            }
            cout << endl;
        }
    }

    return 0;
}