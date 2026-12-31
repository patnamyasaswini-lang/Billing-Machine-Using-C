# C-Store Solutions

## Aim

A shopper can choose supermarket products by section, enter quantities and get a bill with a fixed 10% tax. The example below shows how three selections from different sections become a single receipt.

## Choosing products

The catalog has 123 entries across 13 sections. Each section has its own item numbers. Select a section, choose an item and enter its quantity. Answer **y** to continue or **n** to print the bill. Selecting an item again increases its quantity.

![Original section menu with 13 choices](../images/section-menu.jpeg)

## Reproduce the receipt

Run the [C-Store program](../src/c_store_solutions.c) using the [build instructions](../README.md#build-and-run). Enter the numbers in each row from left to right, followed by the answer in the last column.

| Section | Item | Quantity | Product | Amount | Add more? |
|---|---|---:|---|---:|:---:|
| 2 | 3 | 4 | Watermelon at 100.00 | 400.00 | y |
| 7 | 8 | 2 | Instant pasta at 50.00 | 100.00 | y |
| 13 | 6 | 7 | Dry fish at 120.00 | 840.00 | n |

The three line amounts add up to **1,340.00**. Multiplying by 0.10 gives **134.00** in tax. The final amount is **1,474.00**.

![Original receipt with a subtotal of 1340.00 and a total of 1474.00](../images/sample-receipt.jpeg)

## How the program works

- Each section stores an array of `struct product` records. A record holds the product name, price and selected quantity.
- A `do ... while` loop repeats the menu. A `switch` chooses the section. The `printProduct` function shows the price and current quantity of each item.
- The `selectProduct` function checks item numbers and limits each product to 9,999 units. The `printSection` function lists purchased items under their section headings.
- The `calculateSubtotal` function multiplies each unit price by its quantity and sums the results. The `calculateTotal` function applies the same 10% rate to each section. The program adds the section totals and prints the subtotal, tax and final amount.

The runnable version corrects syntax and menu errors in the report listing, uses double precision for calculations and shares input and receipt logic across sections. The original screenshots show the earlier console layout. The [tests](../tests/test_store.py) check the receipt, section boundaries, repeated purchases and invalid input.

## Scope

The checkout runs in memory for one shopping session. The [cart version](../src/billing_machine.c) also allows a shopper to review the full cart and remove items before checkout.

Possible extensions include barcode scanning, price updates, inventory tracking, payment processing, invoices and sales reports. Loyalty offers and shopping trend analysis would require purchase history and appropriate customer data controls. A shared inventory service could make stock changes visible to other departments.
