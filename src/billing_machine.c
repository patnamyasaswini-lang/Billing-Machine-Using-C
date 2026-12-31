/* Supermarket billing machine: catalog, cart, and configurable demo tax.
 * Prices are integer hundredths of a currency unit, not floating point.
 */
#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef TAX_PERCENT
#define TAX_PERCENT 10
#endif

#if TAX_PERCENT < 0 || TAX_PERCENT > 100
#error "TAX_PERCENT must be between 0 and 100"
#endif

#define MAX_QUANTITY 9999
#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

typedef struct {
    const char *category;
    const char *name;
    int64_t price_minor;
} Product;

/* The watermelon, instant pasta, and dry fish are from the supplied
 * receipt. Other product names/prices are illustrative catalog entries.
 */
static const Product catalog[] = {
    {"Vegetables",          "1Kg Potato",          4000},
    {"Fruits",              "1Kg Watermelon",     10000},
    {"Decor Items",         "Candle Set",          8000},
    {"Cosmetics",           "Face Wash",          12000},
    {"General Foods",       "1Kg Rice",            6000},
    {"Household Goods",     "Cleaning Cloth",      4500},
    {"Instant Foods",       "75gm-InstantPasta",   5000},
    {"Frozen foods & Icecreams", "Ice Cream",      7000},
    {"Snacks",              "Snack Pack",          2555},
    {"Drinks & Chocolates", "Chocolate Bar",       3500},
    {"Cleanliness & Hygiene", "Hand Soap",         4500},
    {"Dairy & Bread",       "Bread Loaf",          5000},
    {"Meat",                "80gm-Dry Fish",      12000},
};

typedef struct {
    int quantity[COUNT(catalog)];
} Cart;

/* Return false on end-of-input; reject malformed or out-of-range input.
 * A long input line is discarded in full before asking again.
 */
static bool read_number(const char *prompt, long min, long max, long *out) {
    char line[128];
    for (;;) {
        fputs(prompt, stdout);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            return false;
        }
        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Invalid input: line too long.");
            continue;
        }
        errno = 0;
        char *end = NULL;
        long n = strtol(line, &end, 10);
        if (end != line) {
            while (isspace((unsigned char)*end)) ++end;
            if (errno == 0 && *end == '\0' && n >= min && n <= max) {
                *out = n;
                return true;
            }
        }
        printf("Invalid input. Enter a whole number from %ld to %ld.\n", min, max);
    }
}

static void money_string(int64_t amount, char result[32]) {
    snprintf(result, 32, "%" PRId64 ".%02" PRId64, amount / 100, amount % 100);
}

static int64_t subtotal(const Cart *cart) {
    int64_t total = 0;
    for (size_t i = 0; i < COUNT(catalog); ++i) {
        total += catalog[i].price_minor * cart->quantity[i];
    }
    return total;
}

static int64_t tax_on(int64_t amount) {
    /* Round half up to the nearest minor unit on the complete subtotal.
     * Catalog size, prices, and the quantity cap keep arithmetic in range.
     */
    return (amount * TAX_PERCENT + 50) / 100;
}

static void print_catalog(void) {
    puts("\nProduct catalog:");
    printf("%-4s %-26s %-26s %10s\n", "ID", "Category", "Product", "Unit price");
    for (size_t i = 0; i < COUNT(catalog); ++i) {
        char price[32];
        money_string(catalog[i].price_minor, price);
        printf("%-4zu %-26s %-26s %10s\n", i + 1, catalog[i].category, catalog[i].name, price);
    }
}

static void print_receipt(const Cart *cart, bool checkout) {
    const int64_t sub = subtotal(cart);
    const int64_t tax = tax_on(sub);
    char sub_text[32], tax_text[32], total_text[32];
    money_string(sub, sub_text);
    money_string(tax, tax_text);
    money_string(sub + tax, total_text);
    puts(checkout ? "\nFinal bill:" : "\nCart contents:");
    puts("----------------------------------------------------------------------------------");
    printf("%-26s %-24s %10s %8s %10s\n", "Category", "Name", "Unit price", "Quantity", "Amount");
    puts("----------------------------------------------------------------------------------");
    bool any = false;
    for (size_t i = 0; i < COUNT(catalog); ++i) {
        if (cart->quantity[i] == 0) continue;
        any = true;
        char price[32], line[32];
        money_string(catalog[i].price_minor, price);
        money_string(catalog[i].price_minor * cart->quantity[i], line);
        printf("%-26s %-24s %10s %8d %10s\n", catalog[i].category, catalog[i].name,
               price, cart->quantity[i], line);
    }
    if (!any) puts("(Cart is empty)");
    puts("----------------------------------------------------------------------------------");
    printf("Subtotal: %s\n", sub_text);
    printf("Tax (%d%%): %s\n", TAX_PERCENT, tax_text);
    printf("Total bill (including %d%% tax): %s\n", TAX_PERCENT, total_text);
}

static bool add_item(Cart *cart) {
    print_catalog();
    long id, qty;
    if (!read_number("Enter product ID (0 to cancel): ", 0, (long)COUNT(catalog), &id))
        return false;
    if (id == 0) return true;
    size_t i = (size_t)(id - 1);
    int remaining = MAX_QUANTITY - cart->quantity[i];
    if (remaining == 0) {
        puts("Maximum cart quantity reached for this product.");
        return true;
    }
    if (!read_number("Enter quantity: ", 1, remaining, &qty)) return false;
    cart->quantity[i] += (int)qty;
    printf("Added %ld x %s.\n", qty, catalog[i].name);
    return true;
}

static bool remove_item(Cart *cart) {
    print_catalog();
    long id, qty;
    if (!read_number("Enter product ID (0 to cancel): ", 0, (long)COUNT(catalog), &id))
        return false;
    if (id == 0) return true;
    size_t i = (size_t)(id - 1);
    if (cart->quantity[i] == 0) {
        puts("This product is not in your cart.");
        return true;
    }
    if (!read_number("Enter quantity to remove: ", 1, cart->quantity[i], &qty))
        return false;
    cart->quantity[i] -= (int)qty;
    printf("Removed %ld x %s.\n", qty, catalog[i].name);
    return true;
}

int main(void) {
    Cart cart = {{0}};
    puts("SUPERMARKET BILLING MACHINE");
    for (;;) {
        puts("\n1. View product catalog\n2. Add item\n3. View cart\n"
             "4. Remove item\n5. Checkout\n0. Exit");
        long choice;
        if (!read_number("Enter choice: ", 0, 5, &choice)) break;
        switch (choice) {
            case 1: print_catalog(); break;
            case 2: if (!add_item(&cart)) return 0; break;
            case 3: print_receipt(&cart, false); break;
            case 4: if (!remove_item(&cart)) return 0; break;
            case 5: print_receipt(&cart, true); puts("Thank you for shopping!"); return 0;
            case 0: puts("Exited without checkout."); return 0;
        }
    }
    puts("\nInput closed. Exiting.");
    return 0;
}
