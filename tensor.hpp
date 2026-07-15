#pragma once
#include <vector>
#include <iostream>
#include <initializer_list>

class Tensor {
private:
    std::vector<float> data;        // Flat continuous storage for elements
    std::vector<size_t> shape;      // Dimensions of the tensor (e.g., {3, 4})
    std::vector<size_t> strides;    // Memory jumps for each dimension

    // Helper to calculate strides based on the current shape
    void compute_strides() {
        strides.resize(shape.size());
        size_t current_stride = 1;
        
        // Loop backwards safely using standard size_t
        for (size_t i = shape.size(); i > 0; --i) {
            strides[i - 1] = current_stride;
            current_stride *= shape[i - 1];
        }
    }

public:
    // Constructor
    Tensor(std::initializer_list<size_t> init_shape) : shape(init_shape) {
        compute_strides();
        // Allocate total size: multiply all dimensions together
        size_t total_size = 1;
        for (auto dim : shape) total_size *= dim;
        data.resize(total_size, 0.0f); // Initialize with zeros
    }

    // Fill tensor with sequential data for testing
    void fill_sequential() {
        for (size_t i = 0; i < data.size(); ++i) {
            data[i] = static_cast<float>(i);
        }
    }

    // Access an element using 2D coordinates: tensor(row, col)
    float& operator()(size_t row, size_t col) {
        // Systems Math: map 2D coordinates to 1D index using strides
        size_t flat_index = (row * strides[0]) + (col * strides[1]);
        return data[flat_index];
    }

    // Print tensor for visual debugging
    void print() const {
        if (shape.size() != 2) return;
        for (size_t r = 0; r < shape[0]; ++r) {
            for (size_t c = 0; c < shape[1]; ++c) {
                size_t flat_index = (r * strides[0]) + (c * strides[1]);
                std::cout << data[flat_index] << " ";
            }
            std::cout << "\n";
        }
    }
};
