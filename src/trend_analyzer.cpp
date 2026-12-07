
#include "../include/trend_analyzer.h"

TrendResult analyzeDemandTrend(const ProductSales& product) {

    TrendResult result;

    result.productID = product.stockCode;
    result.previousAverage = 0.0;
    result.recentAverage = 0.0;
    result.percentageChange = 0.0;
    result.trend = "INSUFFICIENT DATA";

    const auto& sales = product.dailySales;

    // We need at least 14 days of sales data
    if (sales.size() < 14) {
        return result;
    }

    double previousTotal = 0.0;
    double recentTotal = 0.0;

    // Previous 7 days
    for (size_t i = sales.size() - 14;
         i < sales.size() - 7; i++) {

        previousTotal += sales[i].quantity;
    }

    // Most recent 7 days
    for (size_t i = sales.size() - 7;
         i < sales.size(); i++) {

        recentTotal += sales[i].quantity;
    }

    result.previousAverage = previousTotal / 7.0;
    result.recentAverage = recentTotal / 7.0;

    if (result.previousAverage == 0.0) {

        if (result.recentAverage > 0.0) {
            result.percentageChange = 100.0;
            result.trend = "INCREASING";
        }
        else {
            result.percentageChange = 0.0;
            result.trend = "STABLE";
        }

        return result;
    }

    result.percentageChange =
        ((result.recentAverage - result.previousAverage)
         / result.previousAverage) * 100.0;

    if (result.percentageChange > 10.0) {
        result.trend = "INCREASING";
    }
    else if (result.percentageChange < -10.0) {
        result.trend = "DECREASING";
    }
    else {
        result.trend = "STABLE";
    }

    return result;
}
