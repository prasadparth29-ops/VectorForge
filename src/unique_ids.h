#pragma once
#include <iostream>
#include <vector>
using namespace std;
struct unique_id{
    size_t dim;
    vector<int> idx;
    vector<float> data;
};
bool addvec(unique_id& store, int id, const vector<float>& vec){
    if(vec.size()!=store.dim) return false;
    for(size_t i=0; i<store.idx.size(); i++){
        if(store.idx[i]==id) return false;
    }
    store.idx.push_back(id);
    for(size_t i=0; i<store.dim; i++){
        store.data.push_back(vec[i]);
    }
    return true;
}
void printvec(unique_id& store, size_t p){
    cout<<"ID:"<<store.idx[p]<<endl;
    cout<<"->";
    for(size_t i=0; i<store.dim; i++) cout<<store.data[p*store.dim+i];
    cout<<endl;
}