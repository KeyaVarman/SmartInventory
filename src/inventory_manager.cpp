
#include "../include/inventory_manager.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <limits>

using namespace std;

// ==========================================
// 1. READ INVENTORY CSV
// ==========================================

vector<InventoryItem> readInventoryCSV(
    const string& filename
) {
    vector<InventoryItem> inventory;

    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Cannot open inventory CSV!" << endl;
        return inventory;
    }

    string line;

    getline(file, line); // Skip header

    while (getline(file, line)) {

        if (line.empty()) {
            continue;
        }

        stringstream ss(line);

        InventoryItem item;
        string stock, leadTime;

        getline(ss, item.productID, ',');
        getline(ss, item.productName, ',');
        getline(ss, stock, ',');
        getline(ss, leadTime, ',');

        try {

            item.currentStock = stoi(stock);
            item.leadTime = stoi(leadTime);

            if (item.productID.empty() ||
                item.currentStock < 0 ||
                item.leadTime < 0) {
                continue;
            }

            inventory.push_back(item);

        }
        catch (const exception&) {
            cout << "Skipping invalid inventory row." << endl;
        }
    }

    cout << "Inventory records loaded: "
         << inventory.size() << endl;

    return inventory;
}

// ==========================================
// 2. CALCULATE STANDARD DEVIATION
// ==========================================

double calculateStandardDeviation(
    const vector<int>& dailySales
) {
    if (dailySales.empty()) {
        return 0.0;
    }

    double total = 0.0;

    for (int sale : dailySales) {

        if (sale < 0) {
            throw invalid_argument(
                "Daily sales cannot contain negative values."
            );
        }

        total += sale;
    }

    double mean =
        total / static_cast<double>(dailySales.size());

    double squaredDifference = 0.0;

    for (int sale : dailySales) {
        squaredDifference += pow(sale - mean, 2);
    }

    double variance =
        squaredDifference / dailySales.size();

    return sqrt(variance);
}

// ==========================================
// 3. CALCULATE INVENTORY DECISION
// ==========================================

InventoryResult calculateInventoryDecision(
    const InventoryItem& item,
    double predictedDailyDemand,
    const vector<int>& dailySales
) {

    if (item.currentStock < 0 || item.leadTime < 0) {
        throw invalid_argument(
            "Invalid inventory: negative stock or lead time."
        );
    }

    if (!isfinite(predictedDailyDemand) ||
        predictedDailyDemand < 0.0) {
        throw invalid_argument(
            "Predicted demand must be finite and non-negative."
        );
    }

    InventoryResult result;

    result.productID = item.productID;
    result.productName = item.productName;
    result.currentStock = item.currentStock;
    result.leadTime = item.leadTime;

    result.predictedDailyDemand = predictedDailyDemand;

    // Calculate standard deviation
    double standardDeviation =
        calculateStandardDeviation(dailySales);

    // SAFETY STOCK
    result.safetyStock =
        2.0 * standardDeviation * sqrt(item.leadTime);

    // REORDER POINT
    result.reorderPoint =
        (result.predictedDailyDemand * item.leadTime)
        + result.safetyStock;

    // TARGET STOCK
    result.targetStock =
        (result.predictedDailyDemand *
        (item.leadTime + 7))
        + result.safetyStock;

    // RECOMMENDED ORDER QUANTITY
    if (item.currentStock < result.reorderPoint) {

        double orderQuantity =
            max(0.0, result.targetStock - item.currentStock);

        if (!isfinite(orderQuantity) ||
            orderQuantity > numeric_limits<int>::max()) {
            throw overflow_error(
                "Recommended order quantity is too large."
            );
        }

        result.recommendedOrder =
            static_cast<int>(ceil(orderQuantity));

    } else {

        result.recommendedOrder = 0;
    }

    // PRIORITY CLASSIFICATION
    if (item.currentStock < result.reorderPoint) {

        if (item.currentStock <
            result.predictedDailyDemand * item.leadTime) {

            result.status = "URGENT";

        } else {

            result.status = "RESTOCK SOON";
        }

    } else if (item.currentStock < result.targetStock) {

        result.status = "MONITOR";

    } else {

        result.status = "SUFFICIENT";
    }

    return result;
}
