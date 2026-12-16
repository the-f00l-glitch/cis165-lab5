# CIS-165 Lab 5: Compound Interest and Loan Payments

**Author:** Jeydann Diaz  
**GitHub:** `the-f00l-glitch`  
**Course Section:** CIS-165-B030  

---

## How to Compile and Run

To compile both source files from the terminal with C++17 and warning flags enabled:

**Compound Interest Program:**
```bash
g++ -std=c++17 -Wall -Wextra compound_interest.cpp -o compound_interest
./compound_interest
```

**Loan Payment Program:**
```bash
g++ -std=c++17 -Wall -Wextra loan_payment.cpp -o loan_payment
./loan_payment
```

*Note: On macOS, `g++` invokes `clang++` under the hood and accepts these exact same flags.*

---

## Program Plans

### `compound_interest.cpp` Plan
1. **Inputs:** Prompt the user for `principal` (`double`), `annual_rate_percent` (`double`), and `times_compounded` (`int`) using `cin`.
2. **Percentage Conversion:** Convert `annual_rate_percent` into a decimal (`rate_decimal`) by dividing by a named constant `100.0`.
3. **Calculations:**
   * Compute `amount` using `pow(1.0 + rate_decimal / times_compounded, times_compounded)` from `<cmath>` multiplied by `principal`.
   * Compute `interest_earned` by subtracting `principal` from `amount`.
4. **Output:** Display the interest rate, compounding periods, principal, interest earned, and final savings balance using `fixed`, `setprecision(2)`, and `setw` from `<iomanip>` so the dollar amounts align cleanly.
5. **Planned Tests:** Verify against the assigned values (`$1,000.00`, `4.25%`, `12`) and a custom quarterly scenario (`$3,200.00`, `5.5%`, `4`).

### `loan_payment.cpp` Plan
1. **Inputs:** Prompt the user for `loan_amount` (`double`), `annual_rate_percent` (`double`), and `number_of_payments` (`int`) using `cin`.
2. **Rate Conversion:** Convert `annual_rate_percent` to a monthly decimal rate (`monthly_rate`) by dividing by `100.0` and then by `12.0`.
3. **Calculations:**
   * Store the repeated exponentiation term `pow(1.0 + monthly_rate, number_of_payments)` in an intermediate variable (`growth_factor`) to keep the formula readable.
   * Calculate `monthly_payment` using `((monthly_rate * growth_factor) / (growth_factor - 1.0)) * loan_amount`.
   * Calculate `amount_paid_back` (`monthly_payment * number_of_payments`) and `interest_paid` (`amount_paid_back - loan_amount`) using full unrounded precision.
4. **Output:** Display the loan amount, monthly interest rate, number of payments, monthly payment, total paid back, and total interest paid formatted with `fixed`, `setprecision(2)`, and `setw`.
5. **Planned Tests:** Verify against the assigned values (`$10,000.00`, `12%`, `36`) and a custom 4-year loan (`$18,500.00`, `7.5%`, `48`).

---

## Test Results

| Program and test | Inputs | Expected results | Actual results | Match or correction |
| :--- | :--- | :--- | :--- | :--- |
| **Compound interest — assigned** | Principal: `1000`, Rate: `4.25%`, Times: `12` | Interest: `$43.34`<br>Amount: `$1043.34` | Interest: `$43.34`<br>Amount: `$1043.34` | Match |
| **Compound interest — changed** | Principal: `3200`, Rate: `5.5%`, Times: `4` | `3200 * (1 + 0.055/4)^4 = 3379.66`<br>Interest: `$179.66`<br>Amount: `$3379.66` | Interest: `$179.66`<br>Amount: `$3379.66` | Match |
| **Loan payment — assigned** | Loan: `10000`, Rate: `12%`, Payments: `36` | Monthly Rate: `1.00%`<br>Payment: `$332.14`<br>Paid Back: `$11957.15`<br>Interest: `$1957.15` | Monthly Rate: `1.00%`<br>Payment: `$332.14`<br>Paid Back: `$11957.15`<br>Interest: `$1957.15` | Match |
| **Loan payment — changed** | Loan: `18500`, Rate: `7.5%`, Payments: `48` | Monthly Rate: `0.625%` (`0.63%` shown)<br>Payment: `$447.31`<br>Paid Back: `$21470.82`<br>Interest: `$2970.82` | Monthly Rate: `0.63%`<br>Payment: `$447.31`<br>Paid Back: `$21470.82`<br>Interest: `$2970.82` | Match |

*Note: Both programs prompt for interactive `cin` input at runtime, so no hardcoded test values remain in the source code.*

---

## Code Explanations

1. **Why must a percentage be divided by 100 before using it in a formula?**  
   A percentage expresses a value out of 100 (for instance, `4.25%` equals `0.0425`). Financial formulas require the decimal proportion rather than the whole-number percentage; without dividing by `100`, the calculation would treat `4.25%` as a `425%` growth rate.

2. **How does `pow` represent exponentiation?**  
   C++ does not have an exponentiation operator (`^` is bitwise XOR). The `pow(base, exponent)` function from `<cmath>` takes two floating-point arguments and returns `base` raised to the power of `exponent`.

3. **What does the number of compounding periods change in the savings formula?**  
   It splits the annual interest rate into smaller periodic rates (`rate / times_compounded`) while increasing how many times per year interest is calculated and added to the balance (the exponent). More frequent compounding yields slightly higher total interest because earned interest starts generating its own interest sooner.

4. **How is an annual interest rate converted to a monthly rate?**  
   First, divide the annual percentage rate by `100.0` to convert it into an annual decimal rate. Then divide that decimal by `12.0` to find the interest rate applied to each monthly payment period.

5. **Why should `double` be used for these calculations?**  
   Interest rates, division steps, and exponential growth factors produce fractional values with many decimal places. Using `double` provides 64-bit floating-point precision, preventing integer truncation and minimizing rounding drift.

6. **Why should calculations use full precision when money is displayed to two decimal places?**  
   Rounding an intermediate figure like `monthly_payment` to two decimal places before multiplying by `number_of_payments` compounds the rounding error across every month of the loan. Keeping full `double` precision during math and applying `setprecision(2)` only inside `cout` ensures `amount_paid_back` and `interest_paid` remain accurate.

7. **How are the amount paid back and total interest calculated?**  
   `amount_paid_back` is calculated by multiplying the unrounded `monthly_payment` by `number_of_payments`. Subtracting the original `loan_amount` from `amount_paid_back` gives `interest_paid`.

8. **Why are calculations stored in variables before being displayed?**  
   Storing results in descriptive variables keeps formulas out of `cout` statements, makes the code easier to read and debug, and lets you reuse computed values (like `amount` or `monthly_payment`) in subsequent steps without recalculating them.
