#include "../include/csv_reader.h"
#include "../include/data_processor.h"
#include "../include/forecaster.h"
#include "../include/evaluator.h"
#include "../include/inventory_manager.h"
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

     // Create a lookup table using ProductID

          unordered_map<string, InventoryItem> inventoryMap;

          for (const InventoryItem& item : inventory) {
               inventoryMap[item.productID] = item;
          }


    // STEP 4: Generate forecasts

    cout << "\nDEMAND FORECASTING RESULTS\n";

    cout << fixed << setprecision(2);

    for (const ProductSales& product : products) {

        ForecastResult forecast =
            forecastDemand(product, 7);

     // STEP 4: INVENTORY MANAGEMENT INTEGRATION

auto inventoryEntry =
    inventoryMap.find(product.stockCode);

if (inventoryEntry != inventoryMap.end()) {

    // Use historical daily sales for inventory calculations

    vector<int> dailyQuantities;

    for (const DailySale& sale : product.dailySales) {
        dailyQuantities.push_back(sale.quantity);
    }

    // Use Weighted Moving Average for inventory prediction

    InventoryResult decision =
        calculateInventoryDecision(
            inventoryEntry->second,
            forecast.wmaDailyDemand,
            dailyQuantities
        );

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

        cout << "\n----------------------------------\n";

        cout << "Product ID: "
             << product.stockCode << endl;

        cout << "Product Name: "
             << product.description << endl;

        cout << "Total Historical Sales: "
             << product.totalUnitsSold << endl;

        cout << "\nSimple Moving Average:\n";

        cout << "Predicted Daily Demand: "
             << forecast.smaDailyDemand << endl;

        cout << "Predicted 7-Day Demand: "
             << forecast.smaWeeklyDemand << endl;

        cout << "\nWeighted Moving Average:\n";

        cout << "Predicted Daily Demand: "
             << forecast.wmaDailyDemand << endl;

        cout << "Predicted 7-Day Demand: "
             << forecast.wmaWeeklyDemand << endl;


        // STEP 5: HISTORICAL BACKTESTING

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


        // STEP 6: EVALUATE SMA

        EvaluationResult smaEvaluation =
            evaluateForecast(actual, smaPredicted);

        // STEP 7: EVALUATE WMA

        EvaluationResult wmaEvaluation =
            evaluateForecast(actual, wmaPredicted);


        // STEP 8: DISPLAY EVALUATION RESULTS

        cout << "\nFORECAST EVALUATION\n";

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

    cout << "\nForecasting and Evaluation completed!"
         << endl;

    return 0;
}