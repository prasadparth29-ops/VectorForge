#pragma once
#include <cstddef>
#include <limits>
#include <vector>
using namespace std;
struct KM{
    vector<float> centroids;
    vector<int> labels;
    double inertia=numeric_limits<double>::infinity();
};

KM kmeans(const vector<float>& data, size_t dim, int k,int max_iters=25, unsigned seed=0, int n_init=10);
