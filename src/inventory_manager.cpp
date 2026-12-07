
#include "../include/inventory_manager.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <cmath>
#include <algorithm>
#include <stdexcept>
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

    // Skip empty lines and header
    getline(file, line);
    if (line.empty()) {
        getline(file, line);
    }

    while (getline(file, line)) {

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
        catch (...) {
            cout << "Skipping invalid inventory row." << endl;
        }
    }

    file.close();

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

    double total = 0;

    for (int sale : dailySales) {
        total += sale;
    }

    double mean = total / dailySales.size();

    double squaredDifference = 0;

    for (int sale : dailySales) {

        squaredDifference +=
            pow(sale - mean, 2);
    }

    // Population standard deviation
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
    throw invalid_argument("Invalid inventory: negative stock or lead time");
}

    InventoryResult result;

    result.productID = item.productID;
    result.productName = item.productName;

    result.currentStock = item.currentStock;
    result.leadTime = item.leadTime;

    result.predictedDailyDemand =
        max(0.0, predictedDailyDemand);

    // Calculate standard deviation
    double standardDeviation =
        calculateStandardDeviation(dailySales);


    // SAFETY STOCK

    result.safetyStock =
        2 * standardDeviation * sqrt(item.leadTime);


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

        result.recommendedOrder =
            static_cast<int>(
                ceil(max(0.0,
                result.targetStock - item.currentStock))
            );

    }
    else {

        result.recommendedOrder = 0;
    }


    // PRIORITY CLASSIFICATION

    if (item.currentStock < result.reorderPoint) {

        if (item.currentStock <
            result.predictedDailyDemand * item.leadTime) {

            result.status = "URGENT";
        }
        else {

            result.status = "RESTOCK SOON";
        }
    }

    else if (item.currentStock <
             result.targetStock) {

        result.status = "MONITOR";
    }

    else {

        result.status = "SUFFICIENT";
    }

    return result;
}
