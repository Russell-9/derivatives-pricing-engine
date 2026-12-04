#pragma once
#include "Option.hpp"


enum class OptionStyle: char {
    European,
    American,
};

class BinomialTree {
    private:
        double S_;
        double K_;
        double T_;
        int N_;
        double r_;
        double sigma_;
        OptionType type_;
        OptionStyle style_;
        double dt_;
        double u_;
        double d_;
        double q_;
    
    public:
        BinomialTree(double, double, double, int, double, double, OptionType, OptionStyle);

        double price() const;

        double payoff(double) const;



};
