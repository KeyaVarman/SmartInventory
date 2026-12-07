
# Smart Inventory & Demand Forecasting System

A C++ application that analyzes historical sales data, forecasts product demand, evaluates forecasting accuracy, and provides inventory management recommendations.

## Features

### 1. Sales Data Processing
- Reads sales transactions from CSV files.
- Cleans and processes transaction data.
- Aggregates daily sales for individual products.

### 2. Demand Forecasting
- Simple Moving Average (SMA).
- Weighted Moving Average (WMA).
- Predicts daily and 7-day product demand.

### 3. Forecast Evaluation
Evaluates forecasting accuracy using:
- Mean Absolute Error (MAE).
- Mean Squared Error (MSE).
- Root Mean Squared Error (RMSE).
- Mean Absolute Percentage Error (MAPE).

Also includes historical forecast backtesting.

### 4. Inventory Management
- Calculates safety stock.
- Determines reorder points.
- Calculates target stock levels.
- Recommends order quantities.
- Classifies inventory status as URGENT, RESTOCK SOON, MONITOR, or SUFFICIENT.

### 5. Demand Trend Analysis
Compares two consecutive 7-calendar-day periods to identify:
- INCREASING demand.
- DECREASING demand.
- STABLE demand.
- INSUFFICIENT DATA.

Zero-sales days are included in the daily averages.

### 6. Slow-Moving Product Detection
- Calculates average daily sales.
- Identifies products below a configurable sales threshold.
- Currently uses a threshold of 50 units per day.

### 7. CSV Report Generation
Generates:
- `inventory_report.csv` — inventory decisions and reorder recommendations.
- `slow_moving_report.csv` — detected slow-moving products and their average daily sales.

## Technologies Used

- C++
- C++17
- CSV data processing
- Standard Template Library (STL)
- Git and GitHub

## Project Structure

```text
SmartInventory/
│
├── data/
│   ├── Online Retail.xlsx
│   ├── sales.csv
│   └── inventory.csv
│
├── include/
│   ├── csv_reader.h
│   ├── data_processor.h
│   ├── evaluator.h
│   ├── forecaster.h
│   ├── inventory_manager.h
│   ├── report_generator.h
│   ├── trend_analyzer.h
│   └── slow_moving.h
│
├── src/
│   ├── csv_reader.cpp
│   ├── data_processor.cpp
│   ├── evaluator.cpp
│   ├── forecaster.cpp
│   ├── inventory_manager.cpp
│   ├── report_generator.cpp
│   ├── trend_analyzer.cpp
│   ├── slow_moving.cpp
│   ├── main.cpp
│   └── test_inventory.cpp
│
├── README.md
└── .gitignore
```

## How to Compile

Make sure you have a C++ compiler such as g++ installed.

Run the following command from the project root directory:

```bash
g++ -std=c++17 -Iinclude src/main.cpp src/csv_reader.cpp src/data_processor.cpp src/forecaster.cpp src/evaluator.cpp src/inventory_manager.cpp src/report_generator.cpp src/trend_analyzer.cpp src/slow_moving.cpp -o inventory_new.exe
```

## How to Run

On Windows PowerShell:

```powershell
.\inventory_new.exe
```

## Generated Reports

After successful execution, the application generates:

- `inventory_report.csv`
- `slow_moving_report.csv`

Both files are created in the project root directory.

## Dataset

The project uses the UCI Online Retail dataset, processed into CSV files for sales analysis.

## Future Improvements

- Improve demand forecasting models.
- Add graphical sales and inventory visualizations.
- Analyze all products rather than only the top 30.
- Improve slow-moving inventory analysis using recent sales and stock information.
- Add automated inventory alerts.
