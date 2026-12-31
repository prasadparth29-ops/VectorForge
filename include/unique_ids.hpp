#pragma once
#include <iostream>
#include <vector>
#include <cstddef>
struct unique_id{
    std::size_t dim;
    std::vector<int> idx;
    std::vector<float> data;
};
bool addvec(unique_id& store, int id, const std::vector<float>& vec);
void printvec(unique_id& store, std::size_t p);