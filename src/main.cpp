
#include "../include/csv_reader.h"
#include "../include/data_processor.h"
#include "../include/forecaster.h"
#include "../include/evaluator.h"
#include "../include/inventory_manager.h"
#include "../include/report_generator.h"
#include "../include/trend_analyzer.h"
#include "../include/slow_moving.h"

#include <unordered_map>
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main() {

    // Read sales transactions
    vector<Transaction> transactions = readCSV("data/sales.csv");

    if (transactions.empty()) {
        cout << "No transactions found!" << endl;
        return 1;
    }

    // Process sales data
    vector<ProductSales> products = processTransactions(transactions, 30);

    // Read inventory data
    vector<InventoryItem> inventory = readInventoryCSV("data/inventory.csv");

    unordered_map<string, InventoryItem> inventoryMap;

    for (const InventoryItem& item : inventory) {
        inventoryMap[item.productID] = item;
    }

    vector<InventoryResult> inventoryResults;

    cout << fixed << setprecision(2);

    cout << "\n========== DEMAND FORECASTING RESULTS ==========\n";

    for (const ProductSales& product : products) {

        // Demand forecasting
        ForecastResult forecast = forecastDemand(product, 7);

        // Demand trend analysis
        TrendResult trend = analyzeDemandTrend(product);

        cout << "\n========== DEMAND TREND ANALYSIS ==========\n";
        cout << "Product ID: " << product.stockCode << endl;
        cout << "Trend: " << trend.trend << endl;
        cout << "Previous 7-Day Average: "
             << trend.previousAverage << endl;
        cout << "Recent 7-Day Average: "
             << trend.recentAverage << endl;
        cout << "Demand Change: "
             << trend.percentageChange << "%" << endl;

        // Inventory management
        auto inventoryEntry = inventoryMap.find(product.stockCode);

        if (inventoryEntry != inventoryMap.end()) {

            vector<int> dailyQuantities;

            for (const DailySale& sale : product.dailySales) {
                dailyQuantities.push_back(sale.quantity);
            }

            InventoryResult decision = calculateInventoryDecision(
                inventoryEntry->second,
                forecast.wmaDailyDemand,
                dailyQuantities
            );

            inventoryResults.push_back(decision);

            cout << "\n========== INVENTORY MANAGEMENT ==========\n";
            cout << "Current Stock: "
                 << decision.currentStock << endl;
            cout << "Lead Time: "
                 << decision.leadTime << " days" << endl;
            cout << "Predicted Daily Demand: "
                 << decision.predictedDailyDemand << endl;
            cout << "Safety Stock: "
                 << decision.safetyStock << endl;
            cout << "Reorder Point: "
                 << decision.reorderPoint << endl;
            cout << "Target Stock: "
                 << decision.targetStock << endl;
            cout << "Recommended Order Quantity: "
                 << decision.recommendedOrder << endl;
            cout << "Inventory Status: "
                 << decision.status << endl;

        } else {
            cout << "\nInventory information unavailable for Product ID: "
                 << product.stockCode << endl;
        }

        // Product information
        cout << "\n----------------------------------\n";
        cout << "Product ID: " << product.stockCode << endl;
        cout << "Product Name: " << product.description << endl;
        cout << "Total Historical Sales: "
             << product.totalUnitsSold << endl;

        // Simple Moving Average
        cout << "\nSimple Moving Average:\n";
        cout << "Predicted Daily Demand: "
             << forecast.smaDailyDemand << endl;
        cout << "Predicted 7-Day Demand: "
             << forecast.smaWeeklyDemand << endl;

        // Weighted Moving Average
        cout << "\nWeighted Moving Average:\n";
        cout << "Predicted Daily Demand: "
             << forecast.wmaDailyDemand << endl;
        cout << "Predicted 7-Day Demand: "
             << forecast.wmaWeeklyDemand << endl;

        // Historical forecast evaluation
        const int window = 7;
        const int testDays = 7;

        const vector<DailySale>& sales = product.dailySales;

        if (sales.size() <= window) {
            cout << "\nInsufficient historical data for evaluation.\n";
            continue;
        }

        int startIndex = max(
            window,
            static_cast<int>(sales.size()) - testDays
        );

        vector<double> actual;
        vector<double> smaPredicted;
        vector<double> wmaPredicted;

        for (int i = startIndex; i < static_cast<int>(sales.size()); i++) {

            vector<DailySale> history(
                sales.begin(),
                sales.begin() + i
            );

            ProductSales historicalProduct = product;
            historicalProduct.dailySales = history;

            ForecastResult prediction = forecastDemand(
                historicalProduct,
                window
            );

            actual.push_back(sales[i].quantity);
            smaPredicted.push_back(prediction.smaDailyDemand);
            wmaPredicted.push_back(prediction.wmaDailyDemand);
        }

        EvaluationResult smaEvaluation = evaluateForecast(
            actual,
            smaPredicted
        );

        EvaluationResult wmaEvaluation = evaluateForecast(
            actual,
            wmaPredicted
        );

        cout << "\n========== FORECAST EVALUATION ==========\n";

        cout << "\nSimple Moving Average Evaluation:\n";
        cout << "MAE: " << smaEvaluation.mae << endl;
        cout << "MSE: " << smaEvaluation.mse << endl;
        cout << "RMSE: " << smaEvaluation.rmse << endl;
        cout << "MAPE: " << smaEvaluation.mape << "%" << endl;

        cout << "\nWeighted Moving Average Evaluation:\n";
        cout << "MAE: " << wmaEvaluation.mae << endl;
        cout << "MSE: " << wmaEvaluation.mse << endl;
        cout << "RMSE: " << wmaEvaluation.rmse << endl;
        cout << "MAPE: " << wmaEvaluation.mape << "%" << endl;

        cout << "Evaluation samples: "
             << smaEvaluation.sampleCount << endl;
    }

    // Generate inventory report
    cout << "\n========== INVENTORY REPORT ==========\n";

    if (generateInventoryReport(
            inventoryResults,
            "inventory_report.csv"
        )) {
        cout << "Inventory report generated successfully!\n";
    } else {
        cout << "Failed to generate inventory report!\n";
    }

    // Slow-moving product detection
    cout << "\n========== SLOW-MOVING PRODUCT ANALYSIS ==========\n";

    const double slowMovingThreshold = 50.0;

    vector<SlowMovingResult> slowMovingProducts =
        detectSlowMovingProducts(products, slowMovingThreshold);

    if (slowMovingProducts.empty()) {

        cout << "No slow-moving products detected.\n";

    } else {

        cout << "\nProducts with average daily sales below "
             << slowMovingThreshold << " units:\n\n";

        for (const SlowMovingResult& item : slowMovingProducts) {

            cout << "Product ID: " << item.productID << endl;
            cout << "Product Name: " << item.productName << endl;
            cout << "Average Daily Sales: "
                 << item.averageDailySales << endl;
            cout << "Status: " << item.status << endl;

            cout << "----------------------------------\n";
        }
    }

    // Generate slow-moving products CSV report
    if (generateSlowMovingReport(
            slowMovingProducts,
            "slow_moving_report.csv"
        )) {
        cout << "\nSlow-moving products report generated successfully!\n";
    } else {
        cout << "\nFailed to generate slow-moving products report!\n";
    }

    cout << "\nForecasting and Inventory Analysis completed!\n";

    return 0;
}
