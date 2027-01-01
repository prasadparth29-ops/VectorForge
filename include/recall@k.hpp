#pragma once
#include <vector>
#include <utility>

double recall_k(const std::vector<std::pair<float,int>>& exact, const std::vector<std::pair<float,int>>& approx);