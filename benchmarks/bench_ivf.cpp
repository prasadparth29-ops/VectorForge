#include "timer.hpp"
#include <iostream>
#include <fstream>
#include "loader.hpp"
#include "bruteforce_topk.hpp"
#include "ivf.hpp"
#include "recall@k.hpp"
#include <iomanip>
using namespace std;

int main(){
    cout << fixed << setprecision(10);
    Timer timer;
    ofstream file("benchmark_results.csv");
    if (!file.is_open()) {
        cerr << "Could not open CSV file\n";
        return 1;
    }
    const size_t k=10;
    file<<"k,nprobe_s,build_time,topk_latency_ms,ivf_latency_ms,speedup,recall\n";
    const string base="data/siftsmall/siftsmall_base.fvecs";
    const string qfile="data/siftsmall/siftsmall_query.fvecs";
    size_t dim=get_dim(base);
    if(dim==0) return 1;
    unique_id store{dim, {}, {}}, queries{dim, {}, {}};
    load_fvecs(base, store, 10000);
    load_fvecs(qfile, queries, 100);
    if(store.idx.empty()||queries.idx.empty()) return 1;

    timer.reset();
    IVFidx index=ivf_build(store, 100);
    double build_time=timer.elapsed();
    cout<<"build time "<<build_time<<endl;

    size_t total=0;
    for(const auto& list : index.lists) total+=list.size();
    cout<<"in lists: "<<total<<" of "<<store.idx.size()<<endl;

    vector<vector<float>> query_vectors;
    for(size_t q=0; q<queries.idx.size(); q++) {
        vector<float> query(queries.data.begin()+q*dim,queries.data.begin()+(q+1)*dim);
        query_vectors.push_back(query);
    }

    vector<vector<pair<float,int>>> exact_vectors;
    timer.reset();
    for(size_t q=0; q<queries.idx.size(); q++){
        const auto& query=query_vectors[q];
        auto exact=topk(store, query, k, "l2");
        exact_vectors.push_back(exact);
    }
    double avg_topk_time=(timer.elapsed()/queries.idx.size())*1000;

    for(size_t nprobe: {5,10,15,20,25,30,35,40,45,50,55,60,65,70,75,80,85,90,95,100}){
        vector<vector<pair<float,int>>> approx_vectors(query_vectors.size());
        timer.reset();
        for(size_t q=0; q<queries.idx.size(); q++){
            const auto& query=query_vectors[q];
            auto approx=ivf_search(store, index, query, k, nprobe);
            approx_vectors[q]=approx;
        }
        double avg_ivf_time=(timer.elapsed()/queries.idx.size())*1000;
        double sum=0;
        for(size_t q=0; q<queries.idx.size(); q++){
            const auto& exact=exact_vectors[q];
            const auto& approx=approx_vectors[q];
            sum+=recall_k(exact,approx);
        }
        double speedup=avg_topk_time/avg_ivf_time;
        double recall=sum/queries.idx.size();
        file<<k<<","<<nprobe<<","<<build_time<<","<<avg_topk_time<<","<<avg_ivf_time<<","<<speedup<<","<<recall<<endl;
        cout<<"nprobe "<<nprobe<<" "<<build_time<<" "<<avg_topk_time<<" "<<avg_ivf_time<<" "<<speedup<<" "<<recall<<endl;
    }
    file.close();
}