#pragma once

#include <iostream>
#include <vector>
#include <semaphore>
#include <thread>
#include <chrono>
#include <random>

using Clock = std::chrono::steady_clock;
using time_point = std::chrono::time_point<Clock>;

using namespace std;
