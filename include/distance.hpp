#pragma once
#include <cstddef>
using namespace std;

float dot(const float* vec1, const float* vec2, size_t dim);
float L2(const float* vec1, const float* vec2, size_t dim);
float cosine(const float* vec1, const float* vec2, size_t dim);
