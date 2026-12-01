#include "Option.hpp"
#include "BinomialTree.hpp"
#include <iostream>
#include <iomanip>

int main() {
    const double S = 100.0, K = 100.0, T = 1.0, r = 0.05, sigma = 0.2;

    Option bs(S, K, T, r, sigma, OptionType::Call);
    std::cout << std::setprecision(8);
    std::cout << "Black-Scholes : " << bs.price() << '\n';

    for (int N : {10, 100, 1000}) {
        BinomialTree tree(S, K, T, N, r, sigma, OptionType::Call, OptionStyle::European);
        double p = tree.price();
        std::cout << "N = " << N << " : " << p
                  << "  (ecart : " << p - bs.price() << ")\n";
    }
}