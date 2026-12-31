# VectorForge

A vector search engine built from scratch in C++.

## Done
- Store vectors with unique identifiers and configurable dimensions.
- Dot product, L2 distance, cosine similarity
- Recall@k
- K-means clustering implementation from scratch 

## Build and run (Windows)
```
g++ -std=c++11 -Iinclude src/main.cpp src/distance.cpp -o vectorforge
vectorforge.exe
```