#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

int main()
{
    const double PERCENT_DIVISOR = 100.0;
    const double MONTHS_PER_YEAR = 12.0;
    const int LABEL_WIDTH = 24;
    const int VALUE_WIDTH = 12;

    double loan_amount = 0.0;
    double annual_rate_percent = 0.0;
    int number_of_payments = 0;

    cout << "Enter the loan amount: $";
    cin >> loan_amount;
    cout << "Enter the annual interest rate (%): ";
    cin >> annual_rate_percent;
    cout << "Enter the number of monthly payments: ";
    cin >> number_of_payments;

    // Convert annual percentage rate to monthly decimal rate
    double monthly_rate = (annual_rate_percent / PERCENT_DIVISOR) / MONTHS_PER_YEAR;
    double monthly_rate_percent = monthly_rate * PERCENT_DIVISOR;

    // Calculate monthly payment using compound annuity formula
    double growth_factor = pow(1.0 + monthly_rate, number_of_payments);
    double monthly_payment = ((monthly_rate * growth_factor) / (growth_factor - 1.0)) * loan_amount;

    double amount_paid_back = monthly_payment * number_of_payments;
    double interest_paid = amount_paid_back - loan_amount;

    cout << "\n--- Monthly Loan Payment Report ---\n";
    cout << fixed << setprecision(2);
    cout << left << setw(LABEL_WIDTH) << "Loan Amount:" << "$" << right << setw(VALUE_WIDTH - 1) << loan_amount << "\n";
    cout << left << setw(LABEL_WIDTH) << "Monthly Interest Rate:" << right << setw(VALUE_WIDTH - 1) << monthly_rate_percent << "%\n";
    cout << left << setw(LABEL_WIDTH) << "Number of Payments:" << right << setw(VALUE_WIDTH) << number_of_payments << "\n";
    cout << left << setw(LABEL_WIDTH) << "Monthly Payment:" << "$" << right << setw(VALUE_WIDTH - 1) << monthly_payment << "\n";
    cout << left << setw(LABEL_WIDTH) << "Amount Paid Back:" << "$" << right << setw(VALUE_WIDTH - 1) << amount_paid_back << "\n";
    cout << left << setw(LABEL_WIDTH) << "Interest Paid:" << "$" << right << setw(VALUE_WIDTH - 1) << interest_paid << "\n";

    return 0;
}