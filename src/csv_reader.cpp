#include "../include/csv_reader.h"
vector<string> splitCSVLine(string line) {
    vector<string> fields;
    string field;
    bool insideQuotes = false;
    for (int i = 0; i < line.length(); i++) {
        char ch = line[i];
        if (ch == '"') {
            if (insideQuotes && i + 1 < line.length() && line[i + 1] == '"') {
                field += '"';
                i++;
            }
            else {
                insideQuotes = !insideQuotes;
            }
        }
        else if (ch == ',' && !insideQuotes) {
            fields.push_back(field);
            field = "";
        }
        else {
            field += ch;
        }
    }
    fields.push_back(field);
    return fields;
}

vector<Transaction> readCSV(string filename) {
    vector<Transaction> transactions;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file: "<< filename << endl;
        return transactions;
    }
    string line;
    getline(file, line);
    int rowCount = 0;
    int skippedRows = 0;
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
        vector<string> fields = splitCSVLine(line);
        if (fields.size() != 8) {
            skippedRows++;
            continue;
        }
        try {
            Transaction t;
            t.invoiceNo = fields[0];
            t.stockCode = fields[1];
            t.description = fields[2];
            t.quantity = stoi(fields[3]);
            t.invoiceDate = fields[4];
            t.unitPrice = stod(fields[5]);
            t.customerID = fields[6];
            t.country = fields[7];
            transactions.push_back(t);
            rowCount++;
        }
        catch (...) {
            skippedRows++;
        }
    }
    file.close();
    cout << "CSV reading completed!" << endl;
    cout << "Transactions loaded: " << rowCount << endl;
    cout << "Rows skipped: " << skippedRows << endl;
    return transactions;
}