# C++ High-Performance Tensor Storage Engine

A production-style, lightweight C++ Tensor library engineered explicitly for AI infrastructure applications. This project implements memory-mapped multidimensional views, zero-copy structural transpositions, and 64-byte hardware cache alignment.

## 🚀 Core Features
* **Zero-Copy Architecture**: Perform transposition operations in O(1) time complexity without duplicating data buffers.
* **Cache Alignment**: Uses `std::aligned_alloc` to clamp memory buffers to 64-byte hardware boundaries for optimal CPU cache utility.
* **Resource Safety**: Implements Resource Acquisition Is Initialization (RAII) via custom `std::shared_ptr` deleters to prevent memory leaks.

## 📁 Project Setup
To replicate this inside your GitHub Codespace environment, ensure your workspace mirrors the directory tree layout below:

```text
.
├── CMakeLists.txt
├── CONCEPT.md
├── README.md
├── include/
│   └── tensor.hpp
└── src/
    └── main.cpp
```

## 🛠️ Compilation and Execution

This project utilizes modern optimization flags (`-O3 -march=native`) to force the compiler to leverage the underlying hardware architecture configurations.

### Standard Build (Manual compilation)
```bash
g++ -std=c++20 -O3 src/main.cpp -I ./include/ -o tensor_engine
./tensor_engine
```

### CMake Build (Recommended for expansion)
```bash
cmake -B build
cmake --build build
./build/ai_infra_node
```

## Code Architecture Overview

### Element Reference Interfacing
Element lookup uses standard operator overload syntax, resolving n-dimensional layouts into 1D pointer indexes instantaneously via calculated memory strides:

```cpp
Tensor mat({3, 4});
mat.fill_sequential();

// Access element at Row 1, Column 2
float val = mat(1, 2); 
```

### Zero-Copy Proof Demonstration
Because transpositions swap strides rather than modifying heap storage, updates to a transposed object apply instantly back to the parent tensor:

```cpp
Tensor original({3, 4});
Tensor transposed = original.transpose(); // O(1) operation

transposed(0, 1) = 99.0f; // Modifying the view changes the original data block
```
