#ifndef CSV_READER_H
#define CSV_READER_H
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;
struct Transaction {
    string invoiceNo;
    string stockCode;
    string description;
    int quantity;
    string invoiceDate;
    double unitPrice;
    string customerID;
    string country;
};
vector<Transaction> readCSV(string filename);
#endif