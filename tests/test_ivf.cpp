#include <iostream>
#include <string>
#include <vector>
#include "loader.hpp"
#include "bruteforce_topk.hpp"
#include "ivf.hpp"
#include "recall@k.hpp"
using namespace std;

int main(){
    const string base="data/siftsmall/siftsmall_base.fvecs";
    const string qfile="data/siftsmall/siftsmall_query.fvecs";
    size_t dim=get_dim(base);
    if(dim==0) return 1;
    unique_id store{dim, {}, {}}, queries{dim, {}, {}};
    load_fvecs(base, store, 10000);
    load_fvecs(qfile, queries, 100);
    if(store.idx.empty()||queries.idx.empty()) return 1;
    IVFidx index=ivf_build(store, 100);
    size_t total=0;
    for(const auto& list : index.lists) total+=list.size();
    cout<<"in lists: "<<total<<" of "<<store.idx.size()<<endl;
    for(size_t nprobe: {1, 2, 4, 8, 16, 32, 64, 100}){
        double sum=0;
        for(size_t q=0; q<queries.idx.size(); q++){
            vector<float> query(queries.data.begin()+q*dim, queries.data.begin()+(q+1)*dim);
            auto exact=topk(store, query, 10, "l2");
            auto approx=ivf_search(store, index, query, 10, nprobe);
            sum+=recall_k(exact, approx);
        }
        cout<<"nprobe "<<nprobe<<"  recall@10 "<<sum/queries.idx.size()<<endl;
    }
}