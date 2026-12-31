#pragma once
#include <utility>
#include <string>
#include <vector>
#include "unique_ids.hpp"

std::vector<std::pair<float,int>> topk(const unique_id& store, const std::vector<float>& query, std::size_t k, const std::string& metric); 