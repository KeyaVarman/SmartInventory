
#include "../include/csv_reader.h"
#include "../include/data_processor.h"
#include "../include/forecaster.h"

#include <iostream>
#include <iomanip>

using namespace std;

int main() {

    // STEP 1: Read the sales dataset
    vector<Transaction> transactions =
        readCSV("data/sales.csv");
    cout << "\nCHECKING FIRST 10 TRANSACTIONS\n";
    for (int i = 0; i < 10 && i < transactions.size(); i++) {
        cout << "\nTransaction " << i + 1 << endl;
        cout << "Invoice No: " << transactions[i].invoiceNo << endl;
        cout << "Stock Code: " << transactions[i].stockCode << endl;
        cout << "Description: " << transactions[i].description << endl;
        cout << "Quantity: " << transactions[i].quantity << endl;
        cout << "Invoice Date: " << transactions[i].invoiceDate << endl;
}
    if (transactions.empty()) {

        cout << "No transactions found!" << endl;
        return 1;
    }


    // STEP 2: Process and clean the transactions
    vector<ProductSales> products =
        processTransactions(transactions, 30);


    // STEP 3: Generate forecasts for all selected products

    cout << "\nDEMAND FORECASTING RESULTS\n";

    cout << fixed << setprecision(2);

    for (const ProductSales& product : products) {

        ForecastResult forecast =
            forecastDemand(product, 7);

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
    }

    cout << "\nForecasting completed!" << endl;

    return 0;
}
