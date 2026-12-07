
#include "../include/slow_moving.h"

#include <iostream>
#include <iomanip>
#include <fstream>

std::vector<SlowMovingResult> detectSlowMovingProducts(
    const std::vector<ProductSales>& products,
    double threshold
) {
    std::vector<SlowMovingResult> slowMovingProducts;

    std::cout << "\n========== PRODUCT DAILY SALES CHECK ==========\n";
    std::cout << std::fixed << std::setprecision(2);

    for (const ProductSales& product : products) {

        if (product.dailySales.empty()) {
            continue;
        }

        double totalSales = 0.0;

        for (const DailySale& sale : product.dailySales) {
            totalSales += sale.quantity;
        }

        double averageDailySales =
            totalSales / static_cast<double>(product.dailySales.size());

        std::cout << "Product ID: " << product.stockCode
                  << " | Average daily sales: "
                  << averageDailySales << std::endl;

        if (averageDailySales < threshold) {

            SlowMovingResult result;

            result.productID = product.stockCode;
            result.productName = product.description;
            result.averageDailySales = averageDailySales;
            result.status = "SLOW MOVING";

            slowMovingProducts.push_back(result);
        }
    }

    return slowMovingProducts;
}

// Generate slow-moving product CSV report
bool generateSlowMovingReport(
    const std::vector<SlowMovingResult>& products,
    const std::string& filename
) {
    std::ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    file << "Product ID,Product Name,Average Daily Sales,Status\n";

    file << std::fixed << std::setprecision(2);

    for (const SlowMovingResult& item : products) {
        file << '"' << item.productID << "\","
             << '"' << item.productName << "\","
             << item.averageDailySales << ","
             << '"' << item.status << "\"\n";
    }

    file.close();

    return true;
}
