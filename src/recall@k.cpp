#include "recall@k.hpp"
#include <unordered_set>
using namespace std;

double recall_k(const vector<pair<float,int>>& exact, const vector<pair<float,int>>& approx){
    if(exact.empty()) return 0;
    // if(exact.size()!=approx.size()) return 0;
    size_t total=exact.size();
    unordered_set<int> st;
    for(const auto& p:exact) st.insert(p.second);
    size_t cnt=0;
    for(const auto& p: approx){
        if(st.count(p.second)) cnt++;
    }
    return static_cast<double>(cnt)/total;
}