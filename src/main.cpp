
#include "../include/csv_reader.h"
#include "../include/data_processor.h"
#include "../include/forecaster.h"
#include "../include/evaluator.h"
#include "../include/inventory_manager.h"
#include "../include/report_generator.h"
#include "../include/trend_analyzer.h"

#include <unordered_map>
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

int main() {

    // STEP 1: Read the sales dataset

    vector<Transaction> transactions =
        readCSV("data/sales.csv");

    if (transactions.empty()) {
        cout << "No transactions found!" << endl;
        return 1;
    }

    // STEP 2: Process and clean transactions

    vector<ProductSales> products =
        processTransactions(transactions, 30);

    // STEP 3: Load current inventory

    vector<InventoryItem> inventory =
        readInventoryCSV("data/inventory.csv");

    unordered_map<string, InventoryItem> inventoryMap;

    for (const InventoryItem& item : inventory) {
        inventoryMap[item.productID] = item;
    }

    // Store inventory decisions for the CSV report

    vector<InventoryResult> inventoryResults;

    // STEP 4: Generate forecasts

    cout << "\nDEMAND FORECASTING RESULTS\n";

    cout << fixed << setprecision(2);

    for (const ProductSales& product : products) {

        ForecastResult forecast =
            forecastDemand(product, 7);

        // STEP 5: DEMAND TREND ANALYSIS

        TrendResult trend =
            analyzeDemandTrend(product);

        // Display demand trend

        cout << "\n========== DEMAND TREND ANALYSIS ==========\n";

        cout << "Trend: "
             << trend.trend << endl;

        cout << "Previous 7-Day Average: "
             << trend.previousAverage << endl;

        cout << "Recent 7-Day Average: "
             << trend.recentAverage << endl;

        cout << "Demand Change: "
             << trend.percentageChange << "%" << endl;

        // STEP 6: INVENTORY MANAGEMENT

        auto inventoryEntry =
            inventoryMap.find(product.stockCode);

        if (inventoryEntry != inventoryMap.end()) {

            vector<int> dailyQuantities;

            for (const DailySale& sale : product.dailySales) {
                dailyQuantities.push_back(sale.quantity);
            }

            InventoryResult decision =
                calculateInventoryDecision(
                    inventoryEntry->second,
                    forecast.wmaDailyDemand,
                    dailyQuantities
                );

            // Store inventory decision for report generation

            inventoryResults.push_back(decision);

            // Display inventory recommendations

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
        }
        else {
            cout << "\nInventory information unavailable for Product ID: "
                 << product.stockCode << endl;
        }

        // Display product information

        cout << "\n----------------------------------\n";

        cout << "Product ID: "
             << product.stockCode << endl;

        cout << "Product Name: "
             << product.description << endl;

        cout << "Total Historical Sales: "
             << product.totalUnitsSold << endl;

        // Display SMA forecast

        cout << "\nSimple Moving Average:\n";

        cout << "Predicted Daily Demand: "
             << forecast.smaDailyDemand << endl;

        cout << "Predicted 7-Day Demand: "
             << forecast.smaWeeklyDemand << endl;

        // Display WMA forecast

        cout << "\nWeighted Moving Average:\n";

        cout << "Predicted Daily Demand: "
             << forecast.wmaDailyDemand << endl;

        cout << "Predicted 7-Day Demand: "
             << forecast.wmaWeeklyDemand << endl;

        // STEP 7: HISTORICAL BACKTESTING

        const int window = 7;
        const int testDays = 7;

        const vector<DailySale>& sales =
            product.dailySales;

        if (sales.size() <= window) {

            cout << "\nInsufficient historical data "
                 << "for evaluation.\n";

            continue;
        }

        int startIndex = max(
            window,
            (int)sales.size() - testDays
        );

        vector<double> actual;
        vector<double> smaPredicted;
        vector<double> wmaPredicted;

        // Predict each test day using only earlier days

        for (int i = startIndex;
             i < (int)sales.size();
             i++) {

            vector<DailySale> history(
                sales.begin(),
                sales.begin() + i
            );

            ProductSales historicalProduct = product;

            historicalProduct.dailySales = history;

            ForecastResult prediction =
                forecastDemand(historicalProduct, window);

            actual.push_back(sales[i].quantity);

            smaPredicted.push_back(
                prediction.smaDailyDemand
            );

            wmaPredicted.push_back(
                prediction.wmaDailyDemand
            );
        }

        // STEP 8: EVALUATE SMA

        EvaluationResult smaEvaluation =
            evaluateForecast(actual, smaPredicted);

        // STEP 9: EVALUATE WMA

        EvaluationResult wmaEvaluation =
            evaluateForecast(actual, wmaPredicted);

        // Display evaluation results

        cout << "\n========== FORECAST EVALUATION ==========\n";

        cout << "\nSimple Moving Average Evaluation:\n";

        cout << "MAE: "
             << smaEvaluation.mae << endl;

        cout << "MSE: "
             << smaEvaluation.mse << endl;

        cout << "RMSE: "
             << smaEvaluation.rmse << endl;

        cout << "MAPE: "
             << smaEvaluation.mape << "%" << endl;

        cout << "\nWeighted Moving Average Evaluation:\n";

        cout << "MAE: "
             << wmaEvaluation.mae << endl;

        cout << "MSE: "
             << wmaEvaluation.mse << endl;

        cout << "RMSE: "
             << wmaEvaluation.rmse << endl;

        cout << "MAPE: "
             << wmaEvaluation.mape << "%" << endl;

        cout << "Evaluation samples: "
             << smaEvaluation.sampleCount << endl;
    }

    // STEP 10: GENERATE INVENTORY REPORT

    cout << "\nForecasting and Evaluation completed!"
         << endl;

    if (generateInventoryReport(
            inventoryResults,
            "inventory_report.csv")) {

        cout << "\nInventory report generated successfully!"
             << endl;
    }
    else {
        cout << "\nFailed to generate inventory report!"
             << endl;
    }

    return 0;
}
