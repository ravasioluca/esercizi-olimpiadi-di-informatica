#include <iostream>
#include <vector>

#include "main.cpp"

int main() {
    int N, K, D;
    std::cin >> N >> K >> D;

    std::vector<int> A(N);
    for (int& x : A) std::cin >> x;

    std::vector<int> B = execute(N, K, D, A);
    for (std::size_t i = 0; i < B.size(); ++i) {
        std::cout << B[i];
        if (i + 1 < B.size()) std::cout << " ";
    }
    std::cout << std::endl;
}
