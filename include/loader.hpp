#pragma once
#include "unique_ids.hpp"
#include <fstream>
#include <iostream>

std::size_t load_fvecs(const std::string& path, unique_id& store, std::size_t limit);
std::size_t get_dim(const std::string& path);