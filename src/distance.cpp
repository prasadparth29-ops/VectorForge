#include "distance.hpp"
#include <cmath>
using namespace std;
typedef long long ll;

float dot(const float* vec1, const float* vec2, size_t dim){
    float ans=0;
    for(int i=0; i<dim; i++) ans+=vec1[i]*vec2[i];
    return ans;
}

float L2(const float* vec1, const float* vec2, size_t dim){
    float ans=0;
    for(int i=0; i<dim; i++){
        float curr=vec1[i]-vec2[i];
        curr*=curr;
        ans+=curr;
    }
    return sqrt(ans);
}

float cosine(const float* vec1, const float* vec2, size_t dim){
    float den=dot(vec2,vec2,dim)*dot(vec1,vec1,dim);
    if (den == 0.0f) return 0.0f;
    float num=dot(vec1,vec2,dim);
    float ans=num/sqrt(den);
    return ans;
}