#include <kmeans.hpp>
#include <algorithm>
#include <numeric>
#include <vector> 
#include <limits>
#include <random>
#include <stdexcept>
using namespace std;
typedef long long ll;

struct KM{
    vector<float> centroids;
    vector<int> labels;
    double inertia=numeric_limits<double>::infinity();
};
float dist(const float* vec1, const float* vec2, size_t dim){
    float ans=0;
    for(size_t i=0; i<dim; i++){
        float curr=vec1[i]-vec2[i];
        curr*=curr;
        ans+=curr;
    }
    return ans;
}
KM kmeans_once(const vector<float>& data, size_t dim, int k, int max_iters, unsigned seed){
    size_t n=data.size()/dim;
    mt19937 rng(seed);
    KM result;
    result.labels.assign(n,-1);
    vector<size_t> idx(n);
    iota(idx.begin(), idx.end(),0);
    shuffle(idx.begin(), idx.end(), rng);
    for(int i=0;i<k;i++){
        for(size_t j=dim*(idx[i]); j<dim*(idx[i]+1); j++){
            result.centroids.push_back(data[j]);
        }
    }
    for(int i=0; i<max_iters; i++){
        vector<int> labels(n);
        for(size_t p=0; p<n; p++){
            int lab=-1;
            float distance=numeric_limits<float>::infinity();
            // vector<float> curr;
            // for(size_t j=0; j<dim; j++) curr.push_back(data[p*dim+j]);
            for(int j=0; j<k; j++){
                // vector<float> centr;
                // for(int m=0; m<dim; m++) centr.push_back(result.centroids[j*dim+m]);
                // float inert=dist(curr.data(),centr.data(),dim);
                float inert=dist(data.data()+p*dim, result.centroids.data()+j*dim, dim);
                if(inert<distance){
                    distance=inert;
                    lab=j;
                }
            }
            labels[p]=lab;
        }
        if(labels==result.labels) break;
        else result.labels=labels;
        vector<float> cluster_sum(k*dim,0);
        vector<int> kth_freq(k);
        for(size_t i=0; i<data.size(); i++){
            cluster_sum[result.labels[i/dim]*dim+i%dim]+=data[i];
            kth_freq[result.labels[i/dim]]++;
        }
        for(int i=0; i<k; i++){
            if(kth_freq[i]!=0) kth_freq[i]/=dim;
        }
        for(int i=0; i<k*dim; i++){
            if(kth_freq[i/dim]!=0) result.centroids[i]=cluster_sum[i]/kth_freq[i/dim];
        }
        bool reseeded=false;
        for(int c=0; c<k; c++){
            if(kth_freq[c]==0){
                size_t r=rng()%n;
                for(size_t d=0; d<dim; d++) result.centroids[c*dim+d]=data[r*dim+d];
                reseeded=true;
            }
        }
        if(reseeded) result.labels.assign(n,-1);
    }
    double total=0;
    for(size_t p=0; p<n; p++){
        int lab=-1;
        float distance=numeric_limits<float>::infinity();
        for(int j=0; j<k; j++){
            float inert=dist(data.data()+p*dim, result.centroids.data()+j*dim, dim);
            if(inert<distance){
                distance=inert;
                lab=j;
            }
        }
        result.labels[p]=lab;
        total+=distance;
    }
    result.inertia=total;
    return result;
}

KM KMeans(const vector<float>& data, size_t dim, int k, int max_iters=25, unsigned seed=0, int n_init=10){
    if(dim==0||data.empty()||data.size()%dim!=0) throw invalid_argument("bad data or dim");
    if(k<=0||(size_t)k>data.size()/dim||max_iters<1||n_init<1) throw invalid_argument("bad k, max_iters or n_init");
    KM ans;
    for(int i=0; i<n_init; i++){
        KM curr=kmeans_once(data,dim,k,max_iters,seed+i);
        if(curr.inertia<ans.inertia) ans=curr;
    }
    return ans;
}