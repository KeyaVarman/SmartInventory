
#ifndef FORECASTER_H
#define FORECASTER_H

#include "data_processor.h"
#include <vector>

using namespace std;

// Stores the forecasting results for one product
struct ForecastResult {

    double smaDailyDemand;
    double wmaDailyDemand;

    double smaWeeklyDemand;
    double wmaWeeklyDemand;
};

// Calculates Simple Moving Average
double simpleMovingAverage(
    const vector<DailySale>& sales,
    int endIndex,
    int window
);

// Calculates Weighted Moving Average
double weightedMovingAverage(
    const vector<DailySale>& sales,
    int endIndex,
    int window
);

// Calculates both forecasts for a product
ForecastResult forecastDemand(
    const ProductSales& product,
    int window = 7
);

#endif
