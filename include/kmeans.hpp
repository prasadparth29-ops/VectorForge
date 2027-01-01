#pragma once
#include <cstddef>
#include <limits>
#include <vector>
struct KM{
    std::vector<float> centroids;
    std::vector<int> labels;
    double inertia=std::numeric_limits<double>::infinity();
};

float squaredL2(const float* vec1, const float* vec2, std::size_t dim);
KM KMeans(const std::vector<float>& data, std::size_t dim, int k,int max_iters=25, unsigned seed=0, int n_init=10);