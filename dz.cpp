#include <iostream>
#include <vector>
#include <chrono>
using namespace std;
int main()
{
    const int N = 100000000;
    vector<int> mass; // контейнирование?
    // mass.reserve(N); // резервирование массива под n элементов
    using clock = chrono::steady_clock;
    // auto startime = clock::now(); //определен тип переменной
    long long sum = 0;
    for (int i = 0; i < N; i++)
    {
        auto startime = clock::now();
        mass.push_back(100);
        auto endtime = clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(endtime - startime);
        sum += duration.count();
    }
    // auto endtime = clock::now();

    cout << sum << " microseconds\n";

    double sred = (double)sum / N;
    mass.clear();
    for (int i = 0; i < N; i++)
    {
        auto startime = clock::now();
        mass.push_back(100);
        auto endtime = clock::now();
        auto duration = chrono::duration_cast<chrono::microseconds>(endtime - startime);
        if (duration.count() > sred)
        {
            cout << i << endl;
        }
    }
    return 0;
}