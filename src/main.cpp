#include "distance.hpp"
#include <iostream>
using namespace std;

int main() {
    float a[] = {1, 0};
    float b[] = {3, 4};
    cout << "dot: " << dot(a, b, 2) << '\n';
    cout << "L2: " << L2(a, b, 2) << '\n';
    cout << "cosine similarity: " << cosine(a, b, 2) << '\n';
}