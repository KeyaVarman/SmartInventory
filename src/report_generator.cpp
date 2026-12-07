
#include "../include/report_generator.h"

#include <fstream>
#include <iomanip>

using namespace std;

bool generateInventoryReport(
    const vector<InventoryResult>& results,
    const string& filename
) {
    ofstream file(filename);

    if (!file.is_open()) {
        return false;
    }

    // CSV column headings
    file << "Product ID,"
         << "Product Name,"
         << "Current Stock,"
         << "Lead Time,"
         << "Predicted Daily Demand,"
         << "Safety Stock,"
         << "Reorder Point,"
         << "Target Stock,"
         << "Recommended Order,"
         << "Status\n";

    file << fixed << setprecision(2);

    // Write each product's inventory information
    for (const InventoryResult& item : results) {

        file << '"' << item.productID << "\","
             << '"' << item.productName << "\","
             << item.currentStock << ","
             << item.leadTime << ","
             << item.predictedDailyDemand << ","
             << item.safetyStock << ","
             << item.reorderPoint << ","
             << item.targetStock << ","
             << item.recommendedOrder << ","
             << '"' << item.status << "\"\n";
    }

    file.close();

    return true;
}
