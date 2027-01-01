#include "loader.hpp"
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;

std::size_t get_dim(const std::string& path){
    ifstream file(path,ios::binary);
    int d=0;
    if(!file||!file.read((char*)&d,sizeof(d))||d<=0) return 0;
    return d;
}
size_t load_fvecs(const string& path, unique_id& store, size_t limit){
    ifstream file(path,ios::binary);
    if(!file){
        cerr<<"cant open file";
        return 0;
    }
    int d=0;
    size_t cnt=0;
    unordered_set<float> st;
    while(cnt<limit&&file.read((char*)&d,sizeof(d))){
        if(d<0||static_cast<size_t>(d)!=store.dim){
            cerr<<"wrong dim"<<endl;
            break;
        }
        vector<float> curr(d);
        if(!file.read((char*)curr.data(),d*sizeof(float))){
            cerr<<"file is cut off"<<endl;
            break;
        }
        if(!addvec(store, cnt, curr)){
            cerr<<"couldn't add vec"<<endl;
            break;
        }
        cnt++;
    }
    return cnt;
}