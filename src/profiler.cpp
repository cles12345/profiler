#include "profiler.hpp"

size_t Profiler::memory_allocated = 0;
size_t Profiler::peak_memory_allocated = 0;

void Profiler::begin()
{
    start = std::chrono::high_resolution_clock::now();
    is_running = true;
}   

void Profiler::stop()
{
    if (is_running)
    {

        end = std::chrono::high_resolution_clock::now();
        duration = end - start;
        is_running = false;
    }
}   

double Profiler::time_taken(time_unit unit)
{
    if (is_running)
    {
        stop();
    }
    
    double value = 0;
    switch (unit)
    {
    case time_unit::MS: value = duration.count() * 1000.0; break;
    case time_unit::S: value = duration.count(); break;
    default: assert(false && "unknow time unit");
    }
    return value;
}

void Profiler::reset()
{
    duration = std::chrono::duration<double>(0);;
    is_running = false;
}

void *operator new(std::size_t size)
{    
    Profiler::memory_allocated += size;
    Profiler::peak_memory_allocated += size;

    void* ptr = malloc(size + sizeof(std::size_t));
    if (!ptr) throw std::bad_alloc();

    *static_cast<std::size_t*>(ptr) = size;
    return static_cast<char*>(ptr) + sizeof(std::size_t);
}

void *operator new[](size_t size)
{
    Profiler::memory_allocated += size;
    Profiler::peak_memory_allocated += size;

    void* ptr = malloc(size + sizeof(std::size_t));
    if (!ptr) throw std::bad_alloc();

    *static_cast<std::size_t*>(ptr) = size;
    return static_cast<char*>(ptr) + sizeof(std::size_t);
}

void operator delete(void* ptr) noexcept
{
    if (!ptr) return;

    std::size_t* size_ptr = static_cast<std::size_t*>(ptr);
    size_ptr--;
    std::size_t size = *size_ptr;
    
    Profiler::memory_allocated -= size;
    free(size_ptr);
}

void operator delete[](void* ptr) noexcept 
{
    if (!ptr) return;

    std::size_t* size_ptr = static_cast<std::size_t*>(ptr);
    size_ptr--;
    std::size_t size = *size_ptr;
    
    Profiler::memory_allocated -= size;
    free(size_ptr);
}