#include "search.hpp"

using namespace std;

vector<size_t> sequential_search(const vector<string> &data, const string &pattern)
{
    vector<size_t> result;

    for (size_t i = 0; i < data.size(); ++i)
    {
        if (data[i].find(pattern) != string::npos)
        {
            result.push_back(i);
        }
    }
    return result;
}