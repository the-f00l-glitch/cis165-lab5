#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main()
{
    const double PERCENT_DIVISOR = 100.0;
    const int LABEL_WIDTH = 22;
    const int VALUE_WIDTH = 12;

    double principal = 0.0;
    double annual_rate_percent = 0.0;
    int times_compounded = 0;

    cout << "Enter the principal balance: $";
    cin >> principal;
    cout << "Enter the annual interest rate (%): ";
    cin >> annual_rate_percent;
    cout << "Enter the number of times compounded per year: ";
    cin >> times_compounded;

    // Convert percentage to decimal and calculate compound amount
    double rate_decimal = annual_rate_percent / PERCENT_DIVISOR;
    double amount = principal * pow(1.0 + rate_decimal / times_compounded, times_compounded);
    double interest_earned = amount - principal;

    cout << "\n--- Savings Account Report ---\n";
    cout << fixed << setprecision(2);
    cout << left << setw(LABEL_WIDTH) << "Interest Rate:" << right << setw(VALUE_WIDTH - 1) << annual_rate_percent << "%\n";
    cout << left << setw(LABEL_WIDTH) << "Times Compounded:" << right << setw(VALUE_WIDTH) << times_compounded << "\n";
    cout << left << setw(LABEL_WIDTH) << "Principal:" << "$" << right << setw(VALUE_WIDTH - 1) << principal << "\n";
    cout << left << setw(LABEL_WIDTH) << "Interest Earned:" << "$" << right << setw(VALUE_WIDTH - 1) << interest_earned << "\n";
    cout << left << setw(LABEL_WIDTH) << "Amount in Savings:" << "$" << right << setw(VALUE_WIDTH - 1) << amount << "\n";

    return 0;
}