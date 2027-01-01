#include "ivf.hpp"
#include "unique_ids.hpp"
#include "kmeans.hpp"
#include "distance.hpp"
#include <algorithm>
#include <vector>
using namespace std;

IVFidx ivf_build(const unique_id& store, int nlist){
    IVFidx idx;
    KM curr=KMeans(store.data,store.dim,nlist,10,0,1);
    idx.centroids=curr.centroids;
    idx.lists.resize(nlist);
    for(int i=0; i<curr.labels.size(); i++) idx.lists[curr.labels[i]].push_back(i);
    return idx;
}

vector<pair<float,int>> ivf_search(const unique_id& store, const IVFidx& idx, const vector<float>& query, size_t k, size_t nprobe){
    if(query.size()!=store.dim) return {};
    vector<pair<float,size_t>> distances;
    for(int i=0; i<idx.lists.size(); i++){
        distances.push_back({L2(query.data(), idx.centroids.data()+i*store.dim,store.dim),i});
    }
    nprobe=min(nprobe, distances.size());
    partial_sort(distances.begin(), distances.begin()+nprobe, distances.end());
    distances.resize(nprobe);
    vector<pair<float,int>> ans;
    for(const auto& d:distances){
        for(size_t x:idx.lists[d.second]){
            ans.push_back({L2(query.data(), store.data.data()+x*store.dim,store.dim), store.idx[x]});
        }
    }
    k=min(k,ans.size());
    partial_sort(ans.begin(), ans.begin()+k, ans.end());
    ans.resize(k);
    return ans;
}