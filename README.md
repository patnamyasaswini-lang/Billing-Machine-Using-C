# Billing Machine Using C Programming

A supermarket checkout program in C that calculates an itemized bill with **10% tax**. Both versions reproduce the sample receipt below.

| Program | How it works |
|---|---|
| [C-Store Solutions](src/c_store_solutions.c) | Choose from 123 catalog entries across 13 sections, enter quantities and print a receipt grouped by section. |
| [Cart version](src/billing_machine.c) | Browse 13 example products by ID, view the cart, remove items and check out. This version stores money in integer hundredths. |

[Project report and screenshots](docs/c-store-solutions.md) · [Section menu](images/section-menu.jpeg) · [Receipt](images/sample-receipt.jpeg) · [Test results](outputs/test-results.txt)

## Build and run

Use a C11 compiler such as GCC. Build each program separately because each has its own main function.

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic src/c_store_solutions.c -o c_store_solutions
./c_store_solutions
```

For the cart version, run the following commands.

```sh
gcc -std=c11 -Wall -Wextra -Wpedantic src/billing_machine.c -o billing_machine
./billing_machine
```

On Windows with MinGW, run the executables from PowerShell using `.\c_store_solutions.exe` or `.\billing_machine.exe`. With Make installed, `make` builds both programs.

## Sample bill

In **C-Store**, enter section 2, item 3, quantity 4. Answer **y** and enter section 7, item 8, quantity 2. Answer **y** again and enter section 13, item 6, quantity 7. Answer **n** to finish.

In the **cart version**, use option 2 to add product IDs 2, 7 and 13 with quantities 4, 2 and 7 respectively. Option 3 shows the cart, option 4 removes items and option 5 prints the bill.

| Item | Unit price | Quantity | Line total |
|---|---:|---:|---:|
| 1Kg Watermelon | 100.00 | 4 | 400.00 |
| 75gm-InstantPasta | 50.00 | 2 | 100.00 |
| 80gm-Dry Fish | 120.00 | 7 | 840.00 |
| **Subtotal** | | | **1340.00** |
| **Tax (10%)** | | | **134.00** |
| **Final bill** | | | **1474.00** |

![Original supplied billing output showing the sample items and total](images/original-billing-output.webp)

## Verification

Run `make test` with Python 3 installed. The [C-Store tests](tests/test_store.py) check all 13 section boundaries, the sample receipt, repeated selections and invalid input. The [cart tests](tests/test_billing.py) cover seven cases including removal, empty checkout and rounding.

[Cart sample session](outputs/sample-session.txt) · [Test output for both programs](outputs/test-results.txt)
