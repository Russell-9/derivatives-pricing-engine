#include "BinomialTree.hpp"
#include "Validation.hpp"
#include <cmath>
#include <stdexcept>
#include <vector>
#include <algorithm>

BinomialTree::BinomialTree(double S, double K, double T, int N, double r, double sigma, OptionType type, OptionStyle style)
    : S_(S), K_(K), T_(T), N_(N), r_(r), sigma_(sigma), type_(type), style_(style) {
    requirePositiveFinite(S, "S");
    requirePositiveFinite(K, "K");
    requirePositiveFinite(T, "T");
    requirePositiveFinite(N, "N");
    requirePositiveFinite(sigma, "sigma");

    if (!std::isfinite(r)) {
        throw std::invalid_argument("r doit etre fini");
    }

    this->dt_ = T / double(N);
    this->u_ = std::exp(sigma * std::sqrt(dt_));
    this->d_ = 1.0 / u_;
    this->q_ = (std::exp(r * dt_) - d_) / (u_ - d_);
    if (!(0.0 < q_ && q_ < 1.0)) {
        throw std::invalid_argument("q doit être strictement entre 0 et 1 ");
    }
}

double BinomialTree::payoff(double spot) const {
    return (type_ == OptionType::Call)
        ? std::max(spot - K_, 0.0)
        : std::max(K_ - spot, 0.0);
}

double BinomialTree::price() const {
    std::vector<double> valeur(N_ + 1);

    // Valeurs à maturité (pas N_)
    for (int j = 0; j <= N_; ++j) {
        double spot = S_ * std::pow(u_, j) * std::pow(d_, N_ - j);
        valeur[j] = payoff(spot);
    }

    // Rétropropagation de N_ - 1 jusqu'à 0
    for (int i = N_ - 1; i >= 0; --i) {
        for (int j = 0; j <= i; ++j) {
            double continuation = std::exp(-r_ * dt_) * (q_ * valeur[j + 1] + (1.0 - q_) * valeur[j]);

            if (style_ == OptionStyle::American) {
                double spot = S_ * std::pow(u_, j) * std::pow(d_, i - j);
                double exercice = payoff(spot);
                valeur[j] = std::max(continuation, exercice);
            } else {
                valeur[j] = continuation;
            }
        }
    }

    return valeur[0];
}