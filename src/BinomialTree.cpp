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

                                if (!(std::isfinite(r))) {
                                    throw std::invalid_argument("r doit etre fini");
                                }

                                this->dt_ = T/double(N);
                                this->u_ = exp(sigma*sqrt(dt_));
                                this->d_ = 1/u_;
                                this->q_ = (exp(r*dt_) - d_)/(u_ - d_);
                                if (!(0 < q_ && q_ < 1)) {
                                    throw std::invalid_argument("q doit être strictement entre 0 et 1 ");
                                }
}


double BinomialTree::price() const {
        std::vector<double> valeur(N_ + 1);
        for (int i = 0; i <= N_; i++) {
            if (type_ == OptionType::Call) {
                valeur[i] = std::max(S_ * std::pow(u_, i) * std::pow(d_, N_ - i) - K_, 0.0);
            }
            else {
                valeur[i] = std::max(K_ - S_ * std::pow(u_, i) * std::pow(d_, N_ - i), 0.0);
            }
        }

        for (int i = N_ - 1; i >= 0; i--) {
            for (int j = 0; j <= i; j++) {
                valeur[j] = std::exp(-r_ * dt_)*(q_ * valeur[j + 1] + (1 - q_) * valeur[j] );
            }
        }
    
    return valeur[0];
}




