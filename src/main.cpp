#include "Option.hpp"
#include "BinomialTree.hpp"
#include <iostream>
#include <iomanip>

int main() {
    const double S = 100.0, K = 100.0, T = 1.0, r = 0.05, sigma = 0.2;

    std::cout << std::setprecision(8);

    Option bsCall(S, K, T, r, sigma, OptionType::Call);
    std::cout << "Black-Scholes Call : " << bsCall.price() << '\n';

    Option bsPut(S, K, T, r, sigma, OptionType::Put);
    std::cout << "Black-Scholes Put  : " << bsPut.price() << '\n';

    std::cout << "\nCall Option (European)\n";
    for (int N : {10, 100, 1000}) {
        BinomialTree tree(S, K, T, N, r, sigma, OptionType::Call, OptionStyle::European);
        double p = tree.price();
        std::cout << "N = " << N << " : " << p
                  << "  (ecart : " << p - bsCall.price() << ")\n";
    }

    std::cout << "\nPut Option (European)\n";
    for (int N : {10, 100, 1000}) {
        BinomialTree tree(S, K, T, N, r, sigma, OptionType::Put, OptionStyle::European);
        double p = tree.price();
        std::cout << "N = " << N << " : " << p
                  << "  (ecart : " << p - bsPut.price() << ")\n";
    }

    // Comparaison European vs American pour N = 1000
    const int N = 1000;
    BinomialTree callEu(S, K, T, N, r, sigma, OptionType::Call, OptionStyle::European);
    BinomialTree callAm(S, K, T, N, r, sigma, OptionType::Call, OptionStyle::American);
    BinomialTree putEu(S, K, T, N, r, sigma, OptionType::Put, OptionStyle::European);
    BinomialTree putAm(S, K, T, N, r, sigma, OptionType::Put, OptionStyle::American);

    std::cout << "\nArbre binomial (N = " << N << ")\n";
    std::cout << "Call Europeen  : " << callEu.price() << '\n';
    std::cout << "Call Americain : " << callAm.price() << '\n';
    std::cout << "Put Europeen   : " << putEu.price() << '\n';
    std::cout << "Put Americain  : " << putAm.price() << '\n';

    return 0;
}