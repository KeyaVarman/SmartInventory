
#ifndef SLOW_MOVING_H
#define SLOW_MOVING_H

#include "data_processor.h"
#include <vector>
#include <string>

struct SlowMovingResult {
    std::string productID;
    std::string productName;
    double averageDailySales;
    std::string status;
};

std::vector<SlowMovingResult> detectSlowMovingProducts(
    const std::vector<ProductSales>& products,
    double threshold = 1.0
);

bool generateSlowMovingReport(
    const std::vector<SlowMovingResult>& products,
    const std::string& filename
);

#endif
