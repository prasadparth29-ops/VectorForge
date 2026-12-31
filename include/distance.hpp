#pragma once
#include <cstddef>

float dot(const float* vec1, const float* vec2, std::size_t dim);
float L2(const float* vec1, const float* vec2, std::size_t dim);
float cosine(const float* vec1, const float* vec2, std::size_t dim);
