
#ifndef TREND_ANALYZER_H
#define TREND_ANALYZER_H

#include "data_processor.h"
#include <string>

struct TrendResult {
    std::string productID;
    double previousAverage;
    double recentAverage;
    double percentageChange;
    std::string trend;
};

TrendResult analyzeDemandTrend(
    const ProductSales& product
);

#endif
