
#include "../include/inventory_manager.h"

#include <iostream>
#include <vector>
#include <cmath>
#include <cassert>

using namespace std;

int main() {

    cout << "====================================\n";
    cout << "   INVENTORY MODULE TESTING\n";
    cout << "====================================\n\n";

    // TEST 0: Inventory CSV Reading

cout << "TEST 0: Inventory CSV Reading\n";

vector<InventoryItem> inventory =
    readInventoryCSV("data/inventory.csv");

assert(!inventory.empty());

cout << "Products loaded: "
     << inventory.size() << endl;

cout << "First product: "
     << inventory[0].productID << endl;

cout << "PASS\n\n";


    // TEST 1: Standard deviation

    vector<int> sales = {8, 10, 12, 10, 10};

    double sd = calculateStandardDeviation(sales);

    cout << "TEST 1: Standard Deviation\n";
    cout << "Calculated SD: " << sd << endl;

    assert(abs(sd - sqrt(1.6)) < 0.001);

    cout << "PASS\n\n";


    // TEST 2: Inventory decision

    InventoryItem item;

    item.productID = "85123A";
    item.productName = "TEST PRODUCT";
    item.currentStock = 20;
    item.leadTime = 3;

    vector<int> dailySales = {8, 10, 12, 10, 10};

    InventoryResult result =
        calculateInventoryDecision(
            item,
            10.0,
            dailySales
        );


    cout << "TEST 2: Inventory Decision\n";

    cout << "Product: " << result.productName << endl;

    cout << "Safety Stock: "
         << result.safetyStock << endl;

    cout << "Reorder Point: "
         << result.reorderPoint << endl;

    cout << "Target Stock: "
         << result.targetStock << endl;

    cout << "Recommended Order: "
         << result.recommendedOrder << endl;

    cout << "Status: "
         << result.status << endl;


    assert(result.recommendedOrder > 0);

    assert(result.status == "URGENT");

    cout << "PASS\n\n";


    // TEST 3: Sufficient inventory

    item.currentStock = 200;

    InventoryResult sufficient =
        calculateInventoryDecision(
            item,
            10.0,
            dailySales
        );

    cout << "TEST 3: Sufficient Stock\n";

    cout << "Recommended Order: "
         << sufficient.recommendedOrder << endl;

    cout << "Status: "
         << sufficient.status << endl;

    assert(sufficient.recommendedOrder == 0);

    assert(sufficient.status == "SUFFICIENT");

    cout << "PASS\n\n";


    // TEST 4: Zero demand

    InventoryItem slowProduct;

    slowProduct.productID = "TEST002";
    slowProduct.productName = "SLOW PRODUCT";
    slowProduct.currentStock = 10;
    slowProduct.leadTime = 3;

    InventoryResult zeroDemand =
        calculateInventoryDecision(
            slowProduct,
            0.0,
            {0, 0, 0, 0, 0}
        );

    cout << "TEST 4: Zero Demand\n";

    cout << "Recommended Order: "
         << zeroDemand.recommendedOrder << endl;

    cout << "Status: "
         << zeroDemand.status << endl;

    assert(zeroDemand.recommendedOrder == 0);

    cout << "PASS\n\n";


    cout << "====================================\n";
    cout << " ALL INVENTORY TESTS COMPLETED!\n";
    cout << "====================================\n";

    return 0;
}
