#include <iostream>
#include <string>
#include "loader.hpp"
using namespace std;

int main(){
    const string path="data/siftsmall/siftsmall_base.fvecs";
    unique_id load{128,{},{}};
    cout<<"limit 10000:"<<load_fvecs(path, load, 10000)<<endl;
    return 0;
}