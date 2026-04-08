#include <iostream>
#include "decoder.h"


void print(const char *content) {
    std::cout << content << std::endl;
}

void print(const double *arrays, int len, int num=1) {
    for (int i = 0; i < num; ++i) {
        for (int j = 0; j < len; ++j)
            std::cout << arrays[i * len + j] << ", ";
        std::cout << std::endl;
    }
}

int main() {
    // initialize experiment settings
    const int N = 2;
    const int L = 16;
    const int nvar = 2;
    int bases[nvar] = {2, 2};
    const int psize = 4;
    double prior[psize] = {0.10, 0.01, 0.09, 0.80};
    // initialize list decoder
    ListIterator decoder = ListIterator(N, L, bases, nvar);
    decoder.reset();
    double *priors = new double[N * psize];
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < psize; ++j)
            priors[i * psize + j] = prior[j];
    decoder.set_priors(priors);
    delete[] priors;
    // active number
    int nact = 1;
    // main loop: step 1, decode U^0_0
    print("\nStep 1, decode U^0_0");
    int var = 0;
    int index = 0;
    double *prob = decoder.get_probs(var, index);
    print(prob, psize, nact);
    int nfork = nact * 2;
    int *values = new int[nfork]{0, 1};
    int *from = new int[nfork]{0, 0};
    decoder.set_values(var, index, values, from, nfork);
    nact = nfork;
    delete[] prob;
    delete[] values;
    delete[] from;
    // main loop: step 2, decode U^1_0
    print("\nStep 2, decode U^1_0");
    var = 1;
    index = 0;
    prob = decoder.get_probs(var, index);
    print(prob, psize, nact);
    nfork *= 2;
    values = new int[nfork]{0, 1, 0, 1};
    from = new int[nfork]{0, 0, 1, 1};
    decoder.set_values(var, index, values, from, nfork);
    nact = nfork;
    delete[] prob;
    delete[] values;
    delete[] from;
    // main loop: step 3, decode U^0_1
    print("\nStep 3, decode U^0_1");
    var = 0;
    index = 1;
    prob = decoder.get_probs(var, index);
    print(prob, psize, nact);
    nfork = nact * 2;
    values = new int[nfork]{0, 1, 0, 1, 0, 1, 0, 1};
    from = new int[nfork]{0, 0, 1, 1, 2, 2, 3, 3};
    decoder.set_values(var, index, values, from, nfork);
    nact = nfork;
    delete[] prob;
    delete[] values;
    delete[] from;
    // main loop: step 4, decode U^1_1
    print("\nStep 4, decode U^1_1");
    var = 1;
    index = 1;
    prob = decoder.get_probs(var, index);
    print(prob, psize, nact);
    nfork = nact * 2;
    values = new int[nfork]{0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1};
    from = new int[nfork]{0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7};
    decoder.set_values(var, index, values, from, nfork);
    nact = nfork;
    delete[] prob;
    delete[] values;
    delete[] from;
    // ending
    print("\nThe delte distributions of final codewords are:");
    prob = decoder.get_roots();
    print(prob, N * psize, nact);
    return 0;
}