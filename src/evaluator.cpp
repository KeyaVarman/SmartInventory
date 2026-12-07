#include "../include/evaluator.h"

#include <iostream>
#include <cmath>
#include <stdexcept>
#include <limits>

using namespace std;


// Validate input data
void validateInput(
    const vector<double>& actual,
    const vector<double>& predicted
) {

    if (actual.empty() || predicted.empty()) {
        throw invalid_argument("Input vectors cannot be empty.");
    }

    if (actual.size() != predicted.size()) {
        throw invalid_argument("Actual and predicted sizes must match.");
    }
}


// 1. MEAN ABSOLUTE ERROR

double calculateMAE(
    const vector<double>& actual,
    const vector<double>& predicted
) {

    validateInput(actual, predicted);

    double totalError = 0.0;

    for (size_t i = 0; i < actual.size(); i++) {

        totalError += abs(actual[i] - predicted[i]);
    }

    return totalError / actual.size();
}


// 2. MEAN SQUARED ERROR

double calculateMSE(
    const vector<double>& actual,
    const vector<double>& predicted
) {

    validateInput(actual, predicted);

    double totalError = 0.0;

    for (size_t i = 0; i < actual.size(); i++) {

        double error = actual[i] - predicted[i];

        totalError += error * error;
    }

    return totalError / actual.size();
}


// 3. ROOT MEAN SQUARED ERROR

double calculateRMSE(
    const vector<double>& actual,
    const vector<double>& predicted
) {

    return sqrt(calculateMSE(actual, predicted));
}


// 4. MEAN ABSOLUTE PERCENTAGE ERROR

double calculateMAPE(
    const vector<double>& actual,
    const vector<double>& predicted
) {

    validateInput(actual, predicted);

    double totalPercentageError = 0.0;
    size_t count = 0;

    for (size_t i = 0; i < actual.size(); i++) {

        // Avoid division by zero
        if (actual[i] == 0) {
            continue;
        }

        double error =
            abs(actual[i] - predicted[i]) / abs(actual[i]);

        totalPercentageError += error * 100;

        count++;
    }

    if (count == 0) {
        return numeric_limits<double>::quiet_NaN();
    }

    return totalPercentageError / count;
}


// 5. CALCULATE ALL EVALUATION METRICS

EvaluationResult evaluateForecast(
    const vector<double>& actual,
    const vector<double>& predicted
) {

    validateInput(actual, predicted);

    EvaluationResult result;

    result.mae = calculateMAE(actual, predicted);

    result.mse = calculateMSE(actual, predicted);

    result.rmse = calculateRMSE(actual, predicted);

    result.mape = calculateMAPE(actual, predicted);

    result.sampleCount = actual.size();

    result.mapeSampleCount = 0;

    for (double value : actual) {

        if (value != 0) {
            result.mapeSampleCount++;
        }
    }

    return result;
}