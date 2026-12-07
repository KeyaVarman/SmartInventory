#include "../include/data_processor.h"
#include <iostream>
#include <unordered_map>
#include <map>
#include <algorithm>
#include <ctime>
#include <cstdio>
using namespace std;
struct ProductAccumulator {
    string description;
    long long totalUnitsSold = 0;
    map<string, int> dailyTotals;
};

string convertDate(string date) {

    int day, month, year;
    int hour, minute;

    int result = sscanf(
        date.c_str(),
        "%d-%d-%d %d:%d",
        &day, &month, &year, &hour, &minute
    );

    if (result != 5) {
        return "";
    }

    // Check basic date and time ranges
    if (month < 1 || month > 12 ||
        day < 1 || day > 31 ||
        hour < 0 || hour > 23 ||
        minute < 0 || minute > 59) {

        return "";
    }

    // Validate the actual calendar date
    int daysInMonth[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Check for leap years
    bool leapYear =
        (year % 400 == 0) ||
        (year % 4 == 0 && year % 100 != 0);

    if (leapYear) {
        daysInMonth[1] = 29;
    }

    if (day > daysInMonth[month - 1]) {
        return "";
    }

    char buffer[11];

    snprintf(
        buffer,
        sizeof(buffer),
        "%04d-%02d-%02d",
        year, month, day
    );

    return string(buffer);
}

string nextDate(string date) {
    int year, month, day;
    if (sscanf(date.c_str(),"%d-%d-%d",&year, &month, &day) != 3) {
        return "";
    }
    tm timeInfo = {};
    timeInfo.tm_year = year - 1900;
    timeInfo.tm_mon = month - 1;
    timeInfo.tm_mday = day + 1;
    mktime(&timeInfo);
    char buffer[11];
    snprintf(buffer,sizeof(buffer),"%04d-%02d-%02d",timeInfo.tm_year + 1900,timeInfo.tm_mon + 1,timeInfo.tm_mday);
    return string(buffer);
}
vector<ProductSales> processTransactions(
    const vector<Transaction>& transactions,
    int topN
) {
    unordered_map<string, ProductAccumulator> products;
    string firstDate = "9999-99-99";
    string lastDate = "0000-00-00";
    int cancelledCount = 0;
    int invalidCount = 0;
    int processedCount = 0;
    for (const Transaction& t : transactions) {
        if (!t.invoiceNo.empty() &&
            t.invoiceNo[0] == 'C') {
            cancelledCount++;
            continue;
        }
        if (t.quantity <= 0) {
            invalidCount++;
            continue;
        }
        if (t.stockCode.empty()) {
            invalidCount++;
            continue;
        }
        string date = convertDate(t.invoiceDate);
        if (date.empty()) {
            invalidCount++;
            continue;
        }
        if (date < firstDate) {
            firstDate = date;
        }
        if (date > lastDate) {
            lastDate = date;
        }
        ProductAccumulator& product = products[t.stockCode];
        if (product.description.empty() &&
            !t.description.empty()) {
            product.description = t.description;
        }
        product.totalUnitsSold += t.quantity;
        product.dailyTotals[date] += t.quantity;
        processedCount++;
    }
    vector<ProductSales> allProducts;
    for (const auto& entry : products) {
        ProductSales p;
        p.stockCode = entry.first;
        p.description = entry.second.description;
        if (p.description.empty()) {
            p.description = "Unknown product";
        }
        p.totalUnitsSold = entry.second.totalUnitsSold;
        for (const auto& daily : entry.second.dailyTotals) {
            DailySale sale;
            sale.date = daily.first;
            sale.quantity = daily.second;
            p.dailySales.push_back(sale);
        }
        allProducts.push_back(p);
    }
    sort(
        allProducts.begin(),
        allProducts.end(),
        [](const ProductSales& a,
           const ProductSales& b) {
            return a.totalUnitsSold > b.totalUnitsSold;
        }
    );
    if (topN < 0) {
        topN = 0;
    }
    if (topN > (int)allProducts.size()) {
        topN = (int)allProducts.size();
    }
    allProducts.resize(topN);
    for (ProductSales& p : allProducts) {
        vector<DailySale> completeHistory;
        string currentDate = firstDate;
        while (currentDate <= lastDate) {
            DailySale sale;
            sale.date = currentDate;
            sale.quantity = 0;
            for (const DailySale& existing : p.dailySales) {
                if (existing.date == currentDate) {
                    sale.quantity = existing.quantity;
                    break;
                }
            }
            completeHistory.push_back(sale);
            currentDate = nextDate(currentDate);
        }
        p.dailySales = completeHistory;
    }
    cout << "\nDATA PROCESSING COMPLETED\n";
    cout << "Valid transactions processed: "<< processedCount << endl;
    cout << "Cancelled transactions ignored: "<< cancelledCount << endl;
    cout << "Invalid transactions ignored: "<< invalidCount << endl;
    cout << "Unique products found: "<< products.size() << endl;
    cout << "Products selected: "<< allProducts.size() << endl;
    cout << "Date range: "<< firstDate << " to " << lastDate << endl;
    return allProducts;
}