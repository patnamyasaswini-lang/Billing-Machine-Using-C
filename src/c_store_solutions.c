/* C-Store Solutions | Section-based supermarket checkout */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>

#define COUNT(a) (int)(sizeof(a) / sizeof((a)[0]))
#define MAX_QUANTITY 9999

struct product {
    char name[50];
    double price;
    int quantity;
};
void printProduct(struct product prod) {
    printf("%s - %.2f - Quantity: %d\n", prod.name, prod.price, prod.quantity);
}

double calculateSubtotal(struct product selectedProducts[], int numProducts) {
    double subtotal = 0.0;
    for (int i = 0; i < numProducts; i++) {
        subtotal += selectedProducts[i].price * selectedProducts[i].quantity;
    }
    return subtotal;
}

double calculateTotal(struct product selectedProducts[], int numProducts, double taxRate) {
    double subtotal = calculateSubtotal(selectedProducts, numProducts);
    double total = subtotal + (subtotal * taxRate);
    return total;
}

static int readNumber(const char *prompt, int limit) {
    char line[80], *end;
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(line, sizeof line, stdin) || (!strchr(line, '\n') && !feof(stdin)))
        return 0;
    errno = 0;
    long value = strtol(line, &end, 10);
    while (isspace((unsigned char)*end)) ++end;
    if (errno || *end || value < 1 || value > limit) return 0;
    return (int)value;
}

static int selectProduct(struct product items[], int count) {
    for (int i = 0; i < count; ++i) {
        printf("%d. ", i + 1);
        printProduct(items[i]);
    }
    int number = readNumber("Enter item number: ", count);
    if (!number) return 0;
    struct product *item = &items[number - 1];
    int quantity = readNumber("Enter quantity: ", MAX_QUANTITY - item->quantity);
    if (!quantity) return 0;
    item->quantity += quantity;
    return 1;
}

static void printSection(const char *name, struct product items[], int count) {
    printf("%s:\n", name);
    for (int i = 0; i < count; ++i) {
        if (items[i].quantity > 0)
            printf("%-30s %8.2f %8d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int main(void) {
    struct product vegetables[] = {
        {"1Kg Onions", 50.00, 0},
        {"1Kg Tomato", 30.00, 0},
        {"1Kg Garlic", 170.00, 0},
        {"1Kg Carrot", 70.00, 0},
        {"1Kg Capsicum", 50.00, 0},
        {"1Kg Green Chillies", 150.00, 0},
        {"1 piece Cauliflower", 30.00, 0},
        {"1Kg Brinjal", 35.00, 0},
    };
    struct product fruits[] = {
        {"1Kg Apple", 200.00, 0},
        {"1Kg Mango", 55.00, 0},
        {"1Kg Watermelon", 100.00, 0},
        {"1Kg Oranges", 100.00, 0},
        {"1 piece Dragonfruit", 80.00, 0},
        {"1Kg Grapes", 170.00, 0},
        {"1Kg Green Apple", 250.00, 0},
        {"1Kg Muskmelon", 60.00, 0},
    };
    struct product decorItems[] = {
        {"5*4 Photo Frame", 400.00, 0},
        {"Flower Vases", 300.00, 0},
        {"Clock", 700.00, 0},
        {"Dream catcher", 300.00, 0},
        {"Idols", 800.00, 0},
        {"Wind Chimes", 600.00, 0},
        {"Artificial plants", 800.00, 0},
        {"Wall Paintings", 2000.00, 0},
    };
    struct product cosmetics[] = {
        {"Lipstick", 300.00, 0},
        {"Eye Liner", 200.00, 0},
        {"250ml-Body Lotion", 325.00, 0},
        {"250ml-Moisturiser", 300.00, 0},
        {"250ml-Sunscreen SPF30", 255.00, 0},
        {"Mirror", 135.00, 0},
        {"Nail Polish", 100.00, 0},
        {"Compact", 250.00, 0},
        {"250ml Foundation", 230.00, 0},
        {"500ml Face wash", 300.00, 0},
    };
    struct product general_foods[] = {
        {"1Kg Rice bag", 70.00, 0},
        {"1Kg wheat flour", 55.00, 0},
        {"Sugar", 70.00, 0},
        {"1Kg Salt", 20.00, 0},
        {"1L Sun flower oil", 120.00, 0},
        {"500gm Urad dal", 130.00, 0},
        {"1Kg Groundnuts", 140.00, 0},
        {"1Kg Green Gram", 180.00, 0},
        {"1Kg Dried Green peas", 100.00, 0},
        {"1Kg Jaggery", 80.00, 0},
    };
    struct product household_goods[] = {
        {"Tooth brush", 30.00, 0},
        {"100gm-Paste", 80.00, 0},
        {"Soaps", 70.00, 0},
        {"1kg-Detergents", 170.00, 0},
        {"Bucket", 300.00, 0},
        {"250ml-Shampoo", 250.00, 0},
        {"Broomstick", 150.00, 0},
        {"Mopstick", 200.00, 0},
        {"Dustbin", 100.00, 0},
        {"Dustpan", 80.00, 0},
    };
    struct product Instant_foods[] = {
        {"420gms-Maggi", 80.00, 0},
        {"60gm-UpmaMix", 30.00, 0},
        {"150gm-Dosa Mix", 100.00, 0},
        {"500gm-Rava Idly Mix", 150.00, 0},
        {"55gm-Soup Mix", 70.00, 0},
        {"200gm-FaloodaMix", 70.00, 0},
        {"90gm-Gel Mix", 50.00, 0},
        {"75gm-InstantPasta", 50.00, 0},
        {"300gm-Curry Mix", 200.00, 0},
        {"180gm-Pancake Mix", 100.00, 0},
    };
    struct product Frozen_foods_nd_Icecreams[] = {
        {"500gm-Family Pack Icecream", 250.00, 0},
        {"100gm-Single Pack Icecream", 80.00, 0},
        {"500gm- FrozenFrenchFries", 150.00, 0},
        {"300gm-ChickenBurgerPatty", 180.00, 0},
        {"350gm-ReadytocookParattos", 100.00, 0},
        {"1kg-FrozenPeas", 200.00, 0},
        {"230gm -InstantPizza", 160.00, 0},
        {"10 pieces-InstantMomos", 160.00, 0},
    };
    struct product Snacks[] = {
        {"30gm-Chips", 250.00, 0},
        {"65gm-BananaChips", 60.00, 0},
        {"250gm-Chochs", 150.00, 0},
        {"750gm-Muesli", 350.00, 0},
        {"350gm-Cerelac", 200.00, 0},
        {"150gm-RoastedPeanuts", 60.00, 0},
        {"180gm -Khakhre", 80.00, 0},
        {"200gm- Popcorn", 40.00, 0},
        {"300gm- Biscuits", 80.00, 0},
        {"400gm-CreamFills", 80.00, 0},
        {"275gm-Cookies", 120.00, 0},
    };
    struct product Drinks_nd_Chocolates[] = {
        {"1L-SoftDrink", 70.00, 0},
        {"1L-FruitJuices", 150.00, 0},
        {"2L-Water", 60.00, 0},
        {"350ml-Energy Drinks", 150.00, 0},
        {"1L-MilkDrinks", 250.00, 0},
        {"500ml-Soda", 100.00, 0},
        {"500ml -Instant Drink Mix", 160.00, 0},
        {"150gm-DarkChocolates", 100.00, 0},
        {"100gm- Milk Chocolates", 180.00, 0},
        {"180gm-White Chocolates", 100.00, 0},
        {"55gm-Rubi Chocolates", 80.00, 0},
    };
    struct product Cleanliness_nd_Hygiene[] = {
        {"lL  liquid dish wash", 150.00, 0},
        {"500gm--Soap dish wash", 70.00, 0},
        {"500ml-Glass Cleaner", 100.00, 0},
        {"1L-FloorCleaner Liquid", 200.00, 0},
        {"500ml-RepellentsLiquids", 250.00, 0},
        {"24 pieces-Repellents patches", 200.00, 0},
        {"250ml -Room Freshners", 300.00, 0},
        {"1L-Toilet Cleaner liquids", 180.00, 0},
        {"1L-HandWash", 200.00, 0},
        {"1piece-Shoe Polish", 100.00, 0},
        {"3piece-SpongWipe", 180.00, 0},
    };
    struct product Dairy_nd_Bread[] = {
        {"250gm-Bread", 30.00, 0},
        {"250gm-Buns", 40.00, 0},
        {"1L-Curd", 50.00, 0},
        {"85gm-Greek Yogurt", 60.00, 0},
        {"200gmCheese", 150.00, 0},
        {"200gm-Paneer", 200.00, 0},
        {"250ml-Fresh Cream", 70.00, 0},
        {"1L-Milk", 70.00, 0},
        {"100gm-Butter", 80.00, 0},
        {"150ml-Lassi", 30.00, 0},
    };
    struct product Meat[] = {
        {"1kg-Chicken", 300.00, 0},
        {"1kg-Mutton", 700.00, 0},
        {"1kg-Fish", 350.00, 0},
        {"1kg-Prawns", 600.00, 0},
        {"1dozen-Eggs", 120.00, 0},
        {"80gm-Dry Fish", 120.00, 0},
        {"250ml-Fresh Cream", 70.00, 0},
        {"200gm-Canned fish", 120.00, 0},
    };

    const double taxRate = 0.10;
    char answer[16];
    do {
        puts("Choose your section:");
        puts("1. Vegetables");
        puts("2. Fruits");
        puts("3. Decor Items");
        puts("4. Cosmetics");
        puts("5. General Foods");
        puts("6. Household Goods");
        puts("7. Instant Foods");
        puts("8. Frozen foods & Icecreams");
        puts("9. Snacks");
        puts("10. Drinks & Chocolates");
        puts("11. Cleanliness & Hygiene");
        puts("12. Dairy & Bread");
        puts("13. Meat");
        int choice = readNumber("Enter your choice: ", 13);
        int added;
        switch (choice) {
            case 1:
                puts("Available Vegetables:");
                added = selectProduct(vegetables, COUNT(vegetables));
                break;
            case 2:
                puts("Available Fruits:");
                added = selectProduct(fruits, COUNT(fruits));
                break;
            case 3:
                puts("Available Decor Items:");
                added = selectProduct(decorItems, COUNT(decorItems));
                break;
            case 4:
                puts("Available Cosmetics:");
                added = selectProduct(cosmetics, COUNT(cosmetics));
                break;
            case 5:
                puts("Available General Foods:");
                added = selectProduct(general_foods, COUNT(general_foods));
                break;
            case 6:
                puts("Available Household Goods:");
                added = selectProduct(household_goods, COUNT(household_goods));
                break;
            case 7:
                puts("Available Instant Foods:");
                added = selectProduct(Instant_foods, COUNT(Instant_foods));
                break;
            case 8:
                puts("Available Frozen foods & Icecreams:");
                added = selectProduct(Frozen_foods_nd_Icecreams, COUNT(Frozen_foods_nd_Icecreams));
                break;
            case 9:
                puts("Available Snacks:");
                added = selectProduct(Snacks, COUNT(Snacks));
                break;
            case 10:
                puts("Available Drinks & Chocolates:");
                added = selectProduct(Drinks_nd_Chocolates, COUNT(Drinks_nd_Chocolates));
                break;
            case 11:
                puts("Available Cleanliness & Hygiene:");
                added = selectProduct(Cleanliness_nd_Hygiene, COUNT(Cleanliness_nd_Hygiene));
                break;
            case 12:
                puts("Available Dairy & Bread:");
                added = selectProduct(Dairy_nd_Bread, COUNT(Dairy_nd_Bread));
                break;
            case 13:
                puts("Available Meat:");
                added = selectProduct(Meat, COUNT(Meat));
                break;
            default:
                puts("Invalid section.");
                return 1;
        }
        if (!added) {
            puts("Invalid item or quantity. Each product allows up to 9999 units.");
            return 1;
        }
        printf("Do you want to add more items to your bill? (y/n): ");
        fflush(stdout);
        if (!fgets(answer, sizeof answer, stdin) ||
            !strchr("yYnN", answer[0]) || !answer[0] ||
            (answer[1] != '\n' && answer[1] != '\0')) return 1;
    } while (answer[0] == 'y' || answer[0] == 'Y');

    puts("\nBill:");
    printf("%-30s %8s %8s\n", "Name", "Price", "Quantity");
    printSection("Vegetables", vegetables, COUNT(vegetables));
    printSection("Fruits", fruits, COUNT(fruits));
    printSection("Decor Items", decorItems, COUNT(decorItems));
    printSection("Cosmetics", cosmetics, COUNT(cosmetics));
    printSection("General Foods", general_foods, COUNT(general_foods));
    printSection("Household Goods", household_goods, COUNT(household_goods));
    printSection("Instant Foods", Instant_foods, COUNT(Instant_foods));
    printSection("Frozen foods & Icecreams", Frozen_foods_nd_Icecreams, COUNT(Frozen_foods_nd_Icecreams));
    printSection("Snacks", Snacks, COUNT(Snacks));
    printSection("Drinks & Chocolates", Drinks_nd_Chocolates, COUNT(Drinks_nd_Chocolates));
    printSection("Cleanliness & Hygiene", Cleanliness_nd_Hygiene, COUNT(Cleanliness_nd_Hygiene));
    printSection("Dairy & Bread", Dairy_nd_Bread, COUNT(Dairy_nd_Bread));
    printSection("Meat", Meat, COUNT(Meat));

    double subtotal =
        calculateSubtotal(vegetables, COUNT(vegetables)) +
        calculateSubtotal(fruits, COUNT(fruits)) +
        calculateSubtotal(decorItems, COUNT(decorItems)) +
        calculateSubtotal(cosmetics, COUNT(cosmetics)) +
        calculateSubtotal(general_foods, COUNT(general_foods)) +
        calculateSubtotal(household_goods, COUNT(household_goods)) +
        calculateSubtotal(Instant_foods, COUNT(Instant_foods)) +
        calculateSubtotal(Frozen_foods_nd_Icecreams, COUNT(Frozen_foods_nd_Icecreams)) +
        calculateSubtotal(Snacks, COUNT(Snacks)) +
        calculateSubtotal(Drinks_nd_Chocolates, COUNT(Drinks_nd_Chocolates)) +
        calculateSubtotal(Cleanliness_nd_Hygiene, COUNT(Cleanliness_nd_Hygiene)) +
        calculateSubtotal(Dairy_nd_Bread, COUNT(Dairy_nd_Bread)) +
        calculateSubtotal(Meat, COUNT(Meat));

    double totalWithTax =
        calculateTotal(vegetables, COUNT(vegetables), taxRate) +
        calculateTotal(fruits, COUNT(fruits), taxRate) +
        calculateTotal(decorItems, COUNT(decorItems), taxRate) +
        calculateTotal(cosmetics, COUNT(cosmetics), taxRate) +
        calculateTotal(general_foods, COUNT(general_foods), taxRate) +
        calculateTotal(household_goods, COUNT(household_goods), taxRate) +
        calculateTotal(Instant_foods, COUNT(Instant_foods), taxRate) +
        calculateTotal(Frozen_foods_nd_Icecreams, COUNT(Frozen_foods_nd_Icecreams), taxRate) +
        calculateTotal(Snacks, COUNT(Snacks), taxRate) +
        calculateTotal(Drinks_nd_Chocolates, COUNT(Drinks_nd_Chocolates), taxRate) +
        calculateTotal(Cleanliness_nd_Hygiene, COUNT(Cleanliness_nd_Hygiene), taxRate) +
        calculateTotal(Dairy_nd_Bread, COUNT(Dairy_nd_Bread), taxRate) +
        calculateTotal(Meat, COUNT(Meat), taxRate);

    printf("Subtotal: %.2f\n", subtotal);
    printf("Tax (10%%): %.2f\n", totalWithTax - subtotal);
    printf("Total bill (including 10%% tax): %.2f\n", totalWithTax);
    return 0;
}
