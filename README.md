# Billing Machine Using C Programming

A console-based supermarket billing system developed in C. It allows users to browse a categorized product catalog, add or remove items, view their cart, and generate a final bill that includes a **10% demonstration tax**.

## Features

- Categorized catalog covering vegetables, fruits, decor, cosmetics, general foods, household goods, instant foods, frozen foods, snacks, drinks, hygiene, dairy and meat.
- Add products by ID and quantity; repeated additions accumulate in the same cart entry.
- Remove items or view the current cart before checkout.
- Automatic calculation of line totals, subtotal, tax and final bill.
- Input validation for invalid choices, product IDs and quantities.
- Integer-based money calculations with tax rounded to the nearest hundredth of a currency unit.
- Simple, portable C11 implementation.

## Working principle

1. Display the product catalog and menu.
2. The customer selects a product and enters its quantity.
3. Store quantities in a cart structure associated with the product catalog.
4. Calculate each line amount as unit price × quantity.
5. Add the line amounts to obtain the subtotal.
6. Calculate 10% tax on the subtotal and add it to the final bill.
7. Print the itemized receipt.

```text
Product selection → Cart management → Subtotal calculation
                                             ↓
                                         10% tax
                                             ↓
                                     Final itemized bill
```

## Sample bill

The supplied screenshot contains these three items. The recreated C program was tested with the same quantities and prices.

| Item | Unit price | Quantity | Line total |
|---|---:|---:|---:|
| 1Kg Watermelon | 100.00 | 4 | 400.00 |
| 75gm-InstantPasta | 50.00 | 2 | 100.00 |
| 80gm-Dry Fish | 120.00 | 7 | 840.00 |
| **Subtotal** | | | **1340.00** |
| **Tax (10%)** | | | **134.00** |
| **Final bill** | | | **1474.00** |

![Original supplied billing output showing the sample items and total](images/original-billing-output.webp)

The original sample screenshot is preserved. The rebuilt program reproduces the amounts, with an updated cart menu and itemized receipt format.

## Build and run

Requires a C11 compiler such as GCC or Clang. No external C libraries are required.

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic src/billing_machine.c -o billing_machine
./billing_machine
```

On Windows with GCC (MinGW):

```powershell
gcc -std=c11 -Wall -Wextra -Wpedantic src/billing_machine.c -o billing_machine.exe
.\billing_machine.exe
```

Alternatively, with Make:

```bash
make
./billing_machine
```

### Menu

| Option | Action |
|---:|---|
| 1 | View product catalog |
| 2 | Add item |
| 3 | View cart |
| 4 | Remove item |
| 5 | Checkout |
| 0 | Exit |

To reproduce the sample, choose Add item (option 2), and enter product IDs 2, 7 and 13 with quantities 4, 2 and 7 respectively. Choose option 5 to print the final bill.

The source defaults to a 10% demonstration tax. To change it for another simulation, compile with, for example, `-DTAX_PERCENT=5`. This is an educational tax model, not an implementation of any jurisdiction's actual tax rules.

## Verification

Compiled successfully using GCC-compatible C11 flags with warnings treated as errors. Seven end-to-end checks passed:

| Test | Result |
|---|---|
| Original screenshot calculation | PASS |
| Empty cart | PASS |
| Repeated additions | PASS |
| Remove quantity | PASS |
| Invalid menu/quantity input | PASS |
| Tax rounding to two decimal places | PASS |
| Quantity limit and end-of-input handling | PASS |

Run these tests with `make test` (Python 3 is only needed for the automated test runner, not the C program).

- [Actual sample execution output](outputs/sample-session.txt)
- [Actual test output](outputs/test-results.txt)
- [C source code](src/billing_machine.c)
- [End-to-end tests](tests/test_billing.py)

## Implementation notes

The C implementation was recreated from the supplied billing objective and receipt screenshot. The other attached text contained a periodic-table program and was unrelated, so it is excluded. The three screenshot products and prices were preserved; the remaining catalog entries are illustrative examples. The application stores the cart in memory and does not process real payments or maintain an inventory database.
