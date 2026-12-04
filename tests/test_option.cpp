#include "Option.hpp"
#include "BinomialTree.hpp"
#include <gtest/gtest.h>
#include <cmath>
#include <stdexcept>

namespace {
    constexpr double S_ATM = 100.0;
    constexpr double S_ITM_CALL = 150.0;
    constexpr double S_DEEP_ITM_PUT = 50.0;
    constexpr double K = 100.0;
    constexpr double T = 1.0;
    constexpr double R = 0.05;
    constexpr double SIGMA = 0.2;
    constexpr int N = 1000;
}

// 1. Validation des paramètres (Option)

TEST(OptionValidation, ThrowsOnNegativeVolatility) {
    EXPECT_THROW(Option(S_ATM, K, T, R, -0.2, OptionType::Call), std::invalid_argument);
}

TEST(OptionValidation, ThrowsOnZeroSpot) {
    EXPECT_THROW(Option(0.0, K, T, R, SIGMA, OptionType::Call), std::invalid_argument);
}

TEST(OptionValidation, ThrowsOnZeroStrike) {
    EXPECT_THROW(Option(S_ATM, 0.0, T, R, SIGMA, OptionType::Call), std::invalid_argument);
}

TEST(OptionValidation, ThrowsOnZeroMaturity) {
    EXPECT_THROW(Option(S_ATM, K, 0.0, R, SIGMA, OptionType::Call), std::invalid_argument);
}


// 2. Modèle analytique Black-Scholes (Option européenne)

TEST(BlackScholesCall, PriceAtTheMoney) {
    Option call(S_ATM, K, T, R, SIGMA, OptionType::Call);
    EXPECT_NEAR(call.price(), 10.4506, 1e-4);
}

TEST(BlackScholesCall, PriceInTheMoney) {
    Option call(S_ITM_CALL, K, T, R, SIGMA, OptionType::Call);
    EXPECT_NEAR(call.price(), 54.9701, 1e-4);
}

TEST(BlackScholesCall, GreeksAtTheMoney) {
    Option call(S_ATM, K, T, R, SIGMA, OptionType::Call);
    EXPECT_NEAR(call.delta(), 0.636831, 1e-5);
    EXPECT_NEAR(call.gamma(), 0.018762, 1e-5);
    EXPECT_NEAR(call.vega(), 37.524, 1e-2);
    EXPECT_NEAR(call.theta(), -6.41403, 1e-4);
    EXPECT_NEAR(call.rho(), 53.2325, 1e-4);
}

TEST(BlackScholesCall, DeltaInTheMoney) {
    Option call(S_ITM_CALL, K, T, R, SIGMA, OptionType::Call);
    EXPECT_NEAR(call.delta(), 0.9912, 1e-4);
}

TEST(BlackScholesPut, PriceAtTheMoney) {
    Option put(S_ATM, K, T, R, SIGMA, OptionType::Put);
    EXPECT_NEAR(put.price(), 5.57353, 1e-4);
}

TEST(BlackScholesPut, PriceOutOfTheMoney) {
    Option put(S_ITM_CALL, K, T, R, SIGMA, OptionType::Put);
    EXPECT_NEAR(put.price(), 0.093083, 1e-6);
}

TEST(BlackScholesPut, GreeksAtTheMoney) {
    Option put(S_ATM, K, T, R, SIGMA, OptionType::Put);
    EXPECT_NEAR(put.delta(), -0.363169, 1e-5);
    EXPECT_NEAR(put.gamma(), 0.018762, 1e-5);
    EXPECT_NEAR(put.vega(), 37.524, 1e-2);
    EXPECT_NEAR(put.theta(), -1.65788, 1e-5);
    EXPECT_NEAR(put.rho(), -41.8905, 1e-4);
}

TEST(BlackScholesPut, DeltaOutOfTheMoney) {
    Option put(S_ITM_CALL, K, T, R, SIGMA, OptionType::Put);
    EXPECT_NEAR(put.delta(), -0.008719, 1e-6);
}

TEST(BlackScholesParity, SatisfiesCallPutParity) {
    Option call(S_ATM, K, T, R, SIGMA, OptionType::Call);
    Option put(S_ATM, K, T, R, SIGMA, OptionType::Put);
    const double expectedDiff = S_ATM - K * std::exp(-R * T);
    EXPECT_NEAR(call.price() - put.price(), expectedDiff, 1e-10);
}

// 3. Arbre binomial — Options européennes (convergence vers Black-Scholes)

TEST(BinomialTreeEuropeanCall, ConvergesToBlackScholesAtTheMoney) {
    BinomialTree tree(S_ATM, K, T, N, R, SIGMA, OptionType::Call, OptionStyle::European);
    Option bsCall(S_ATM, K, T, R, SIGMA, OptionType::Call);
    EXPECT_NEAR(tree.price(), bsCall.price(), 5.0 / N);
}

TEST(BinomialTreeEuropeanCall, ConvergesToBlackScholesInTheMoney) {
    BinomialTree tree(S_ITM_CALL, K, T, N, R, SIGMA, OptionType::Call, OptionStyle::European);
    Option bsCall(S_ITM_CALL, K, T, R, SIGMA, OptionType::Call);
    EXPECT_NEAR(tree.price(), bsCall.price(), 5.0 / N);
}

TEST(BinomialTreeEuropeanPut, ConvergesToBlackScholesAtTheMoney) {
    BinomialTree tree(S_ATM, K, T, N, R, SIGMA, OptionType::Put, OptionStyle::European);
    Option bsPut(S_ATM, K, T, R, SIGMA, OptionType::Put);
    EXPECT_NEAR(tree.price(), bsPut.price(), 5.0 / N);
}

TEST(BinomialTreeEuropeanPut, ConvergesToBlackScholesOutOfTheMoney) {
    BinomialTree tree(S_ITM_CALL, K, T, N, R, SIGMA, OptionType::Put, OptionStyle::European);
    Option bsPut(S_ITM_CALL, K, T, R, SIGMA, OptionType::Put);
    EXPECT_NEAR(tree.price(), bsPut.price(), 5.0 / N);
}


// 4. Arbre binomial — Options américaines (exercice anticipé)

TEST(BinomialTreeAmericanCall, EqualsEuropeanCallWithoutDividendsAtTheMoney) {
    BinomialTree callAm(S_ATM, K, T, N, R, SIGMA, OptionType::Call, OptionStyle::American);
    BinomialTree callEu(S_ATM, K, T, N, R, SIGMA, OptionType::Call, OptionStyle::European);
    EXPECT_NEAR(callAm.price(), callEu.price(), 1e-12);
}

TEST(BinomialTreeAmericanCall, EqualsEuropeanCallWithoutDividendsInTheMoney) {
    BinomialTree callAm(S_ITM_CALL, K, T, N, R, SIGMA, OptionType::Call, OptionStyle::American);
    BinomialTree callEu(S_ITM_CALL, K, T, N, R, SIGMA, OptionType::Call, OptionStyle::European);
    EXPECT_NEAR(callAm.price(), callEu.price(), 1e-12);
}

TEST(BinomialTreeAmericanPut, StrictlyExceedsEuropeanPutAtTheMoney) {
    BinomialTree putAm(S_ATM, K, T, N, R, SIGMA, OptionType::Put, OptionStyle::American);
    BinomialTree putEu(S_ATM, K, T, N, R, SIGMA, OptionType::Put, OptionStyle::European);
    EXPECT_GT(putAm.price(), putEu.price());
}

TEST(BinomialTreeAmericanPut, StrictlyExceedsEuropeanPutOutOfTheMoney) {
    BinomialTree putAm(S_ITM_CALL, K, T, N, R, SIGMA, OptionType::Put, OptionStyle::American);
    BinomialTree putEu(S_ITM_CALL, K, T, N, R, SIGMA, OptionType::Put, OptionStyle::European);
    EXPECT_GT(putAm.price(), putEu.price());
}

TEST(BinomialTreeAmericanPut, DeepInTheMoneyMatchesImmediatePayoff) {
    BinomialTree putAm(S_DEEP_ITM_PUT, K, T, N, R, SIGMA, OptionType::Put, OptionStyle::American);
    const double immediatePayoff = K - S_DEEP_ITM_PUT;
    EXPECT_GE(putAm.price(), immediatePayoff);
    EXPECT_NEAR(putAm.price(), immediatePayoff, 1e-6);
}