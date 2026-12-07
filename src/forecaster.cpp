
#include "../include/forecaster.h"

#include <iostream>

using namespace std;


// --------------------------------------------------
// 1. SIMPLE MOVING AVERAGE
// --------------------------------------------------

double simpleMovingAverage(
    const vector<DailySale>& sales,
    int endIndex,
    int window
) {

    if (window <= 0 || endIndex <= 0) {
        return 0.0;
    }

    // Prevent accessing data outside the vector
    if (endIndex > (int)sales.size()) {
        endIndex = (int)sales.size();
    }

    // Use available data if there are fewer days
    int startIndex = endIndex - window;

    if (startIndex < 0) {
        startIndex = 0;
    }

    double total = 0;
    int count = 0;

    // Calculate total sales over the selected period
    for (int i = startIndex; i < endIndex; i++) {

        total += sales[i].quantity;
        count++;
    }

    if (count == 0) {
        return 0.0;
    }

    return total / count;
}


// --------------------------------------------------
// 2. WEIGHTED MOVING AVERAGE
// --------------------------------------------------

double weightedMovingAverage(
    const vector<DailySale>& sales,
    int endIndex,
    int window
) {

    if (window <= 0 || endIndex <= 0) {
        return 0.0;
    }

    if (endIndex > (int)sales.size()) {
        endIndex = (int)sales.size();
    }

    int startIndex = endIndex - window;

    if (startIndex < 0) {
        startIndex = 0;
    }

    double weightedTotal = 0;
    double totalWeight = 0;

    int weight = 1;

    // Give more importance to recent sales
    for (int i = startIndex; i < endIndex; i++) {

        weightedTotal +=
            static_cast<double>(sales[i].quantity) * weight;

        totalWeight += weight;

        weight++;
    }

    if (totalWeight == 0) {
        return 0.0;
    }

    return weightedTotal / totalWeight;
}


// --------------------------------------------------
// 3. GENERATE FORECASTS FOR ONE PRODUCT
// --------------------------------------------------

ForecastResult forecastDemand(
    const ProductSales& product,
    int window
) {

    ForecastResult result;

    int endIndex = (int)product.dailySales.size();

    // Calculate daily demand using both algorithms
    result.smaDailyDemand =
        simpleMovingAverage(
            product.dailySales,
            endIndex,
            window
        );

    result.wmaDailyDemand =
        weightedMovingAverage(
            product.dailySales,
            endIndex,
            window
        );

    // Predict demand for the next 7 days
    result.smaWeeklyDemand =
        result.smaDailyDemand * 7;

    result.wmaWeeklyDemand =
        result.wmaDailyDemand * 7;

    return result;
}
