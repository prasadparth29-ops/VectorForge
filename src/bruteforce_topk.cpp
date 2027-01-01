#include "bruteforce_topk.hpp"
#include "distance.hpp"
#include <algorithm>
using namespace std;

vector<pair<float,int>> topk(const unique_id& store, const vector<float>& query, size_t k, const string& metric){
    if(query.size()!=store.dim) return {};
    vector<pair<float,int>> vec;
    for(size_t i=0; i<store.idx.size(); i++){
        if(metric=="euclidean"||metric=="l2") vec.push_back({L2(store.data.data()+i*store.dim, query.data(), store.dim),store.idx[i]});
        else if(metric=="dot") vec.push_back({-1*dot(store.data.data()+i*store.dim, query.data(), store.dim),store.idx[i]});
        else vec.push_back({-1*cosine(store.data.data()+i*store.dim, query.data(), store.dim),store.idx[i]});
    }
    k=min(k,vec.size());
    partial_sort(vec.begin(), vec.begin()+k, vec.end());
    vec.resize(k);
    return vec;
}