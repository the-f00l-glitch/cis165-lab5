---

### 4. `AI_REFLECTION.md`

```markdown
# AI Reflection

- **Tools used:** I used an AI coding assistant to structure the project plan, break down the compound interest and amortization formulas into intermediate `double` variables, check style compliance, and draft test tables and documentation explanations.
- **One decision:** The AI suggested writing the monthly payment formula inside a single expression or compactly right before `cout`. I kept each intermediate step in its own named variable (`compounded_factor`, `payment_numerator`, `payment_denominator`, `monthly_payment`) so every calculation is stored before output and easier to trace when checking values.
- **Verification:** I compiled both files with `g++ -std=c++17 -Wall -Wextra` with zero warnings and tested both programs using the assigned cases (`$1,000` at `4.25%` compounded `12` times; `$10,000` at `12%` for `36` months) plus custom test cases (`$2,500` at `6%` compounded `4` times; `$5,000` at `6%` for `24` months), comparing program output against hand-calculated expected figures.
- **Learning:** I can now break multi-part financial formulas into clear C++ variables using `pow` and format currency tables with `fixed`, `setprecision`, and `setw`. I still need more practice designing edge-case input validation and reading compiler messages quickly when types or formatting manipulators are mixed.
