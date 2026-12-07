#ifndef DATA_PROCESSOR_H
#define DATA_PROCESSOR_H
#include "csv_reader.h"
#include <vector>
#include <string>
using namespace std;
struct DailySale {
    string date;
    int quantity;
};
struct ProductSales {
    string stockCode;
    string description;
    long long totalUnitsSold;
    vector<DailySale> dailySales;
};
vector<ProductSales> processTransactions(
    const vector<Transaction>& transactions,
    int topN = 30
);
#endif