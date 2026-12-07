#ifndef EVALUATOR_H
#define EVALUATOR_H

#include <vector>
#include <cstddef>

using namespace std;

// Stores forecasting evaluation results
struct EvaluationResult {

    double mae;
    double mse;
    double rmse;
    double mape;

    size_t sampleCount;
    size_t mapeSampleCount;
};

// Calculates Mean Absolute Error
double calculateMAE(
    const vector<double>& actual,
    const vector<double>& predicted
);

// Calculates Mean Squared Error
double calculateMSE(
    const vector<double>& actual,
    const vector<double>& predicted
);

// Calculates Root Mean Squared Error
double calculateRMSE(
    const vector<double>& actual,
    const vector<double>& predicted
);

// Calculates Mean Absolute Percentage Error
double calculateMAPE(
    const vector<double>& actual,
    const vector<double>& predicted
);

// Calculates all evaluation metrics
EvaluationResult evaluateForecast(
    const vector<double>& actual,
    const vector<double>& predicted
);

#endif