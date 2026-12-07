#include <iostream>
#include "include/forecaster.h"

using namespace std;

int main() {

    vector<DailySale> sales = {
        {"2026-01-01", 10},
        {"2026-01-02", 20},
        {"2026-01-03", 30},
        {"2026-01-04", 40},
        {"2026-01-05", 50},
        {"2026-01-06", 60},
        {"2026-01-07", 70}
    };

    cout << "FORECASTER TESTING\n";
    cout << "-------------------\n";

    double sma = simpleMovingAverage(sales, 7, 7);

    double wma = weightedMovingAverage(sales, 7, 7);

    ProductSales product;

    product.stockCode = "TEST001";
    product.description = "Test Product";
    product.totalUnitsSold = 280;
    product.dailySales = sales;

    ForecastResult result = forecastDemand(product, 7);

    cout << "SMA Daily: " << sma << endl;
    cout << "WMA Daily: " << wma << endl;

    cout << "SMA Weekly: "
         << result.smaWeeklyDemand << endl;

    cout << "WMA Weekly: "
         << result.wmaWeeklyDemand << endl;

    return 0;
}