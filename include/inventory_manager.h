
#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H
#include <string>
#include <vector>
using namespace std;

// Stores the current inventory information
struct InventoryItem {
    string productID;
    string productName;

    int currentStock;
    int leadTime;
};


// Stores the inventory decision results
struct InventoryResult {

    string productID;
    string productName;

    int currentStock;
    int leadTime;

    double predictedDailyDemand;

    double safetyStock;
    double reorderPoint;
    double targetStock;

    int recommendedOrder;

    string status;
};


// Reads inventory information from CSV
vector<InventoryItem> readInventoryCSV(
    const string& filename
);


// Calculates standard deviation of daily sales
double calculateStandardDeviation(
    const vector<int>& dailySales
);


// Calculates inventory recommendations
InventoryResult calculateInventoryDecision(
    const InventoryItem& item,
    double predictedDailyDemand,
    const vector<int>& dailySales
);

#endif
