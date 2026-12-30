#pragma once
#include <utility>
#include <string>
#include <vector>
#include "unique_ids.hpp"
using namespace std;

vector<pair<float,int>> topk(const unique_id& store, const vector<float>& query, size_t k, const string& metric); 