#include "unique_ids.hpp"
#include <vector>
using namespace std;
size_t bulkadd(unique_id& store,const vector<int>& ids, const vector<vector<float>>& vecs){
    if(ids.size()!=vecs.size()) return 0;
    store.idx.reserve(store.idx.size()+vecs.size());
    store.data.reserve(store.data.size()+vecs.size()*store.dim);
    size_t cnt=0;
    unordered_set<float> st;
    for(size_t i=0; i<vecs.size(); i++){
        if(addvec(store,ids[i],vecs[i],st)) cnt++;
    }
    return cnt;
}