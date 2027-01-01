#include <iostream>
#include <vector>
#include "unique_ids.hpp"
struct IVFidx{
    std::vector<float> centroids;
    std::vector<std::vector<size_t>> lists; 
};

IVFidx ivf_build(const unique_id& store, int nlist);
std::vector<std::pair<float,int>> ivf_search(const unique_id& store, const IVFidx& idx, const std::vector<float>& query, std::size_t k, std::size_t nprobe);