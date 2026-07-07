#include "profiler.hpp"
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>

int main()
{
    Profiler profiler;
    profiler.begin();
    std::this_thread::sleep_for(std::chrono::seconds(5));
    float *f = new float[200];
    f[1] = 11;
    delete[] f;
    std::vector<int> k;
    k.push_back(1);
    k.push_back(2);
    profiler.stop();
    std::cout << "time taken: " << profiler.time_taken(time_unit::S)  <<  '\n' << "memory usage: " << Profiler::memory_allocated << '\n' << "peak memory usage: " << Profiler::peak_memory_allocated << '\n';
    return 0;
}