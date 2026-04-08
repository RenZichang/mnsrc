# Overview

This repository provides an open-source implementation of the paper *"Successive Cancellation Decoding for General Monotone Chain Polar Codes"*. While the implementation differs slightly from the pseudocode in the paper (e.g., the use of a buffer-flush strategy), the underlying principles remain exactly the same. To avoid potential confusion, we provide additional explanations for these implementation details.

## 1. Reproducibility of the Paper

We would like to emphasize that this codebase is intended to provide an intuitive demonstration of the proposed list decoding algorithm. Although all core components of the algorithm have been implemented, further development is required to fully reproduce the simulations presented in the *Numerical Results* section of the paper.

In fact, the complete simulation code used in the *Numerical Results* section is available in another repository we developed:  
[https://github.com/RenZichang/plcoding]

We do not directly redirect users to that repository because it is more comprehensive and significantly more complex. It is designed for Linux environments and requires additional setup, making it less suitable for quick understanding. For advanced use cases, we strongly recommend exploring that repository in depth, or extending the current codebase as needed.

## 2. Code Structure

At the initial stage, you may be more interested in understanding the basic principles of this implementation. Below is a brief introduction.

### 2.1 Overall Structure

The codebase consists of three main components: `utils.x`, `decoder.x`, and `test.cpp`. We describe them in detail below.

### 2.1.1 About `utils.x`

The utility library `utils.x` contains four classes:

1. **StepType**: Represents the movement direction of the decoder head pointer;
2. **ND_Shape**: A C++ implementation of multi-dimensional probability arrays, capable of representing tensors of arbitrary shapes and supporting common operations. It leverages the FFTW3 library for efficient cyclic convolution;
3. **Edge**: Implementation of directed edges in the proposed computation graph;
4. **Vertex**: Implementation of vertices (nodes) in the computation graph.

### 2.1.2 About `decoder.x`

The file `decoder.x` implements the core decoding logic:

1. **DecMemory**: Implements the computation graph of the proposed SC decoder, including all directed edges, vertices, and basic operations;
2. **DecHead**: Implements the head pointer of the SC decoder. Note that the functions `lazy_x()` are *not* following the classical lazy-copy strategy, despite their names;
3. **ListIterator**: Implements the SC-List decoder. The key operations are `get_probs()` and `set_values()`, which are used to compute probability distributions at each step and make decisions on the corresponding random variables. The *decoding marginalization* and *partial decision* operations described in the paper are already integrated into these functions.

You may notice that a buffer-flush strategy is used in `DecHead`, which is not described in the paper. This is because it is an implementation detail rather than part of the core algorithm. The motivation is that when overwriting allocated memory blocks, some intermediate data—although no longer needed for future decoding—are still required within the current step and thus must be bufferd. The additional space complexity is bounded by $O(N)$ and does not affect the overall complexity.

We emphasize again that this "lazy" mechanism is fundamentally different from classical lazy-copy strategies—it is a buffer-flush mechanism.

### 2.1.3 About `test.cpp`

The experimental example is provided in `test.cpp`. We perform successive cancellation decoding on two binary sources with code length 2. The joint probability distribution is given as [0.10, 0.01, 0.09, 0.80].

The list size is set to 16, and all bits are information bits (i.e., no frozen bits). It is easy to see that this corresponds to maximum likelihood decoding, since all possible codewords are explored.

At each decoding step, the joint distribution of the corresponding transformed variable is printed. In the final stage, 16 candidate codewords are produced. We strongly recommend stepping through the code with a debugger to gain a more detailed understanding of the decoding process.

## 3. How to Reproduce the Results

We briefly describe how to reproduce the results in the paper. For convenience, denote  
[https://github.com/RenZichang/plcoding/] as `[home/]`.

The experiments in the *Numerical Results* section are located in:

- `[home/blob/main/tests/test_monotone.ipynb]`
- `[home/blob/main/tests/test_list.ipynb]`

These are Jupyter Notebook files.

We implemented the core functionalities in C++ and exposed interfaces to Python 3. This hybrid programming approach allows flexible experimentation without repeatedly implementing auxiliary components in C++.

More specifically:

- The iterative SC decoder proposed in the paper is implemented in  
  `[home/tree/main/plcoding/cpp_core/classics]`;
- The SC-List decoding algorithm for general monotone chain polar codes is implemented in  
  `[home/tree/main/plcoding/cpp_core/monotone]`;
- Functional modules such as monotone chain construction, entropy computation of probability distributions, and polar code construction can be found in  
  `[home/blob/main/plcoding/research/monotone.py]`.