# Architectural Concepts: Zero-Copy & Cache-Aligned Tensor Engine

This document details the systems engineering concepts implemented in Month 1 of the AI Infrastructure roadmap. Building high-performance AI engines requires shifting from high-level mathematical abstractions to low-level hardware constraints.

---

## 1. Decoupling Metadata from Storage (The View Pattern)

In standard software development, arrays are often copied when modified (e.g., resizing, splitting, or transposing). In AI infrastructure, tensors can scale up to tens of gigabytes. Copying data creates massive memory allocation bottlenecks and saturates memory bus bandwidth.

### Implementation Architecture
To solve this, our `Tensor` architecture decouples metadata from physical storage:
1. **Storage Block (`std::shared_ptr<float[]>`)**: A flat, uninterrupted allocation of raw memory on the heap.
2. **Metadata View (`shape`, `strides`)**: High-level structural pointers tracking dimensions and indexing jumps.

[ Tensor Object (View A) ]              [ Tensor Object (View B / Transposed) ]├── shape: {3, 4}                       ├── shape: {4, 3}├── strides: {4, 1}                     ├── strides: {1, 4}└── data pointer ───────────────────────┼──> [ Same Memory Block ]│    [ 0, 1, 2, 3, 4, 5... ]

When a user calls `.transpose()`, the underlying storage block is **never duplicated**. Instead, we copy the lightweight metadata wrappers ($O(1)$ time complexity) and swap the shape and stride arrays. Both tensor objects point to the exact same physical heap address, but read it along different geometric layouts.

---

## 2. Systems Math: Multi-Dimensional Strides

Because RAM is physically structured as a flat, single-dimensional array of addresses, multi-dimensional structures must map to a single index format. We implement a **Row-Major Layout**.

### Stride Computation
A stride represents the number of elements skipped in memory to advance by one index unit along a given dimension. For a 2D matrix of shape `[Rows, Cols]`:
* Moving to the next column skips exactly **1** element.
* Moving to the next row skips **Cols** elements.

$$\text{Flat Index} = (\text{Row Index} \times \text{Row Stride}) + (\text{Col Index} \times \text{Col Stride})$$

By systematically flipping the strides during a transposition, coordinate $(r, c)$ in the original matrix evaluates to exactly the same flat memory location as coordinate $(c, r)$ in the transposed engine view.

---

## 3. Hardware Alignment & Cache Optimization

Modern CPUs process data in chunks rather than individual bytes. 

### The 64-Byte Cache Line
When a thread requests a floating-point value from RAM, the CPU loads a contiguous **64-byte block** (known as a **Cache Line**) into the high-speed L1 cache. A standard single-precision `float` consumes 4 bytes; thus, one cache line holds exactly 16 sequential floats.

### Alignment Consequences
* **Misaligned Data**: If memory begins at an arbitrary heap address, data matrices cross over cache line borders. Fetching a single row could force the CPU to perform two slow RAM access cycles.
* **Aligned Data (`std::aligned_alloc`)**: Forcing our allocation boundary to start at hexadecimal addresses perfectly divisible by 64 allows vector execution units (SIMD registers) to stream chunks of matrix data smoothly without memory stalls.

Misaligned: [Cache Line 1: Data 0-14] [Cache Line 2: Data 15-30]  <-- Requires 2 hardware readsAligned:    [Cache Line 1: Data 0-15] [Cache Line 2: Data 16-31]  <-- Optimized 1 hardware read

