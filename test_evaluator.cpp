#include <iostream>
#include <iomanip>

#include "include/evaluator.h"

using namespace std;

int main() {

    vector<double> actual = {
        100, 120, 150, 130
    };

    vector<double> predicted = {
        90, 110, 140, 125
    };

    EvaluationResult result =
        evaluateForecast(actual, predicted);

    cout << fixed << setprecision(2);

    cout << "\nFORECAST EVALUATION RESULTS\n";
    cout << "---------------------------\n";

    cout << "MAE: " << result.mae << endl;

    cout << "MSE: " << result.mse << endl;

    cout << "RMSE: " << result.rmse << endl;

    cout << "MAPE: " << result.mape << "%" << endl;

    cout << "Samples evaluated: "
         << result.sampleCount << endl;

    cout << "Samples used for MAPE: "
         << result.mapeSampleCount << endl;

    return 0;
}