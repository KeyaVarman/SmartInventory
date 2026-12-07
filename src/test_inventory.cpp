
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

        // TEST 5: RESTOCK SOON

    item.currentStock = 32;

    InventoryResult restock =
        calculateInventoryDecision(
            item,
            10.0,
            dailySales
        );

    cout << "TEST 5: Restock Soon\n";

    cout << "Status: " << restock.status << endl;

    assert(restock.status == "RESTOCK SOON");
    assert(restock.recommendedOrder > 0);

    cout << "PASS\n\n";


    // TEST 6: MONITOR

    item.currentStock = 50;

    InventoryResult monitor =
        calculateInventoryDecision(
            item,
            10.0,
            dailySales
        );

    cout << "TEST 6: Monitor Stock\n";

    cout << "Status: " << monitor.status << endl;

    assert(monitor.status == "MONITOR");
    assert(monitor.recommendedOrder == 0);

    cout << "PASS\n\n";


    // TEST 7: Empty Sales History
    vector<int> emptySales;
    double emptySD = calculateStandardDeviation(emptySales);

    cout << "TEST 7: Empty Sales History\n";
    cout << "SD: " << emptySD << endl;

    assert(emptySD == 0.0);
    cout << "PASS\n\n";


    // TEST 8: Single Sales Value
    vector<int> singleSale = {10};
    double singleSD = calculateStandardDeviation(singleSale);

    cout << "TEST 8: Single Sales Value\n";
    cout << "SD: " << singleSD << endl;

    assert(singleSD == 0.0);
    cout << "PASS\n\n";


    // TEST 9: All Zero Sales
    vector<int> zeroSales = {0, 0, 0, 0};
    double zeroSD = calculateStandardDeviation(zeroSales);

    cout << "TEST 9: All Zero Sales\n";
    cout << "SD: " << zeroSD << endl;

    assert(zeroSD == 0.0);
    cout << "PASS\n\n";


    // TEST 10: Zero Lead Time
    InventoryItem zeroLead;
    zeroLead.productID = "TEST010";
    zeroLead.productName = "ZERO LEAD TIME";
    zeroLead.currentStock = 0;
    zeroLead.leadTime = 0;

    InventoryResult leadResult =
        calculateInventoryDecision(zeroLead, 10.0, {8, 10, 12});

    cout << "TEST 10: Zero Lead Time\n";
    cout << "Safety Stock: " << leadResult.safetyStock << endl;
    cout << "Reorder Point: " << leadResult.reorderPoint << endl;
    cout << "Recommended Order: " << leadResult.recommendedOrder << endl;

    assert(leadResult.safetyStock == 0.0);
    assert(leadResult.reorderPoint == 0.0);
    assert(leadResult.recommendedOrder == 0);
    cout << "PASS\n\n";


    // TEST 11: Zero Current Stock
    InventoryItem noStock;
    noStock.productID = "TEST011";
    noStock.productName = "NO STOCK";
    noStock.currentStock = 0;
    noStock.leadTime = 3;

    InventoryResult noStockResult =
        calculateInventoryDecision(noStock, 10.0, {8, 10, 12});

    cout << "TEST 11: Zero Current Stock\n";
    cout << "Recommended Order: " << noStockResult.recommendedOrder << endl;
    cout << "Status: " << noStockResult.status << endl;

    assert(noStockResult.recommendedOrder > 0);
    assert(noStockResult.status == "URGENT");
    cout << "PASS\n\n";


    // TEST 12: Negative Predicted Demand
    InventoryItem negativeDemand;
    negativeDemand.productID = "TEST012";
    negativeDemand.productName = "NEGATIVE DEMAND";
    negativeDemand.currentStock = 10;
    negativeDemand.leadTime = 3;

    InventoryResult negativeResult =
        calculateInventoryDecision(negativeDemand, -10.0, {0, 0, 0});

    cout << "TEST 12: Negative Predicted Demand\n";
    cout << "Predicted Demand: " << negativeResult.predictedDailyDemand << endl;
    cout << "Recommended Order: " << negativeResult.recommendedOrder << endl;
    cout << "Status: " << negativeResult.status << endl;

    assert(negativeResult.predictedDailyDemand == 0.0);
    assert(negativeResult.recommendedOrder == 0);
    assert(negativeResult.status == "SUFFICIENT");

    cout << "PASS\n\n";



    // TEST 13: Negative Current Stock
    InventoryItem negativeStock;
    negativeStock.productID = "TEST013";
    negativeStock.productName = "NEGATIVE STOCK";
    negativeStock.currentStock = -5;
    negativeStock.leadTime = 3;

    cout << "TEST 13: Negative Current Stock\n";

    try {
        calculateInventoryDecision(negativeStock, 10.0, {8, 10, 12});
        assert(false);
    }
    catch (const invalid_argument&) {
        cout << "Invalid stock rejected\n";
        cout << "PASS\n\n";
    }


    // TEST 14: Negative Lead Time
    InventoryItem negativeLead;
    negativeLead.productID = "TEST014";
    negativeLead.productName = "NEGATIVE LEAD TIME";
    negativeLead.currentStock = 20;
    negativeLead.leadTime = -2;

    cout << "TEST 14: Negative Lead Time\n";

    try {
        calculateInventoryDecision(negativeLead, 10.0, {8, 10, 12});
        assert(false);
    }
    catch (const invalid_argument&) {
        cout << "Invalid lead time rejected\n";
        cout << "PASS\n\n";
    }


    // TEST 15: Extremely High Stock
    InventoryItem highStock;
    highStock.productID = "TEST015";
    highStock.productName = "HIGH STOCK";
    highStock.currentStock = 10000;
    highStock.leadTime = 3;

    InventoryResult highStockResult =
        calculateInventoryDecision(highStock, 10.0, {8, 10, 12});

    cout << "TEST 15: Extremely High Stock\n";
    cout << "Recommended Order: " << highStockResult.recommendedOrder << endl;
    cout << "Status: " << highStockResult.status << endl;

    assert(highStockResult.recommendedOrder == 0);
    assert(highStockResult.status == "SUFFICIENT");
    cout << "PASS\n\n";


    // TEST 16: Zero Stock and Zero Demand
    InventoryItem zeroBoth;
    zeroBoth.productID = "TEST016";
    zeroBoth.productName = "ZERO STOCK AND DEMAND";
    zeroBoth.currentStock = 0;
    zeroBoth.leadTime = 3;

    InventoryResult zeroBothResult =
        calculateInventoryDecision(zeroBoth, 0.0, {0, 0, 0});

    cout << "TEST 16: Zero Stock and Zero Demand\n";
    cout << "Recommended Order: " << zeroBothResult.recommendedOrder << endl;
    cout << "Status: " << zeroBothResult.status << endl;

    assert(zeroBothResult.recommendedOrder == 0);
    assert(zeroBothResult.status == "SUFFICIENT");
    cout << "PASS\n\n";


    // TEST 17: Empty Sales with Positive Demand
    InventoryItem emptyHistory;
    emptyHistory.productID = "TEST017";
    emptyHistory.productName = "EMPTY SALES HISTORY";
    emptyHistory.currentStock = 10;
    emptyHistory.leadTime = 3;

    InventoryResult emptyHistoryResult =
        calculateInventoryDecision(emptyHistory, 10.0, {});

    cout << "TEST 17: Empty Sales with Positive Demand\n";
    cout << "Safety Stock: " << emptyHistoryResult.safetyStock << endl;
    cout << "Recommended Order: " << emptyHistoryResult.recommendedOrder << endl;

    assert(emptyHistoryResult.safetyStock == 0.0);
    assert(emptyHistoryResult.recommendedOrder > 0);
    cout << "PASS\n\n";

    cout << "====================================\n";
    cout << " ALL INVENTORY TESTS COMPLETED!\n";
    cout << "====================================\n";

    return 0;
}
