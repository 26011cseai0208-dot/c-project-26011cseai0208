#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Date
{
    int day, month, year;
};

struct Customer
{
    char name[50];
    char phone[20];
    char address[80];
};

struct LineItem
{
    char itemName[40];
    int quantity;
    double unitPrice;
    double lineTotal;
};

struct Order
{
    int orderId;
    struct Date date;
    struct Customer customer;
    int itemCount;
    struct LineItem *items;
    double subtotal;
    double taxRate;
    double taxAmount;
    double grandTotal;
};

void readText(const char *prompt, char *buffer, int size)
{
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL)
        exit(1);

    buffer[strcspn(buffer, "\n")] = '\0';
}

double readNumber(const char *prompt, double min, double max)
{
    char input[100];
    double number;
    char extra;

    while (1)
    {
        printf("%s", prompt);

        if (fgets(input, sizeof(input), stdin) == NULL)
            exit(1);

        if (sscanf(input, "%lf %c", &number, &extra) == 1 &&
            number >= min && number <= max)
            return number;

        printf("Invalid input. Try again.\n");
    }
}

int readWhole(const char *prompt, int min, int max)
{
    double number;

    while (1)
    {
        number = readNumber(prompt, min, max);

        if (number == (int)number)
            return (int)number;

        printf("Please enter a whole number.\n");
    }
}

int isValidDate(int day, int month, int year)
{
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31};

    if (year < 1900 || year > 2100 || month < 1 || month > 12)
        return 0;

    if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
        daysInMonth[2] = 29;

    return day >= 1 && day <= daysInMonth[month];
}

int readOrder(struct Order *order)
{
    char input[100];
    char extra;

    order->orderId = readWhole("Order ID: ", 1, 1000000000);

    while (1)
    {
        printf("Date (DD MM YYYY): ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            return 0;

        if (sscanf(input, "%d %d %d %c",
                   &order->date.day,
                   &order->date.month,
                   &order->date.year,
                   &extra) == 3 &&
            isValidDate(order->date.day,
                        order->date.month,
                        order->date.year))
            break;

        printf("Invalid date. Try again.\n");
    }

    readText("Customer Name: ", order->customer.name,
             sizeof(order->customer.name));

    readText("Phone: ", order->customer.phone,
             sizeof(order->customer.phone));

    readText("Address: ", order->customer.address,
             sizeof(order->customer.address));

    order->itemCount = readWhole("Number of items: ", 1, 50);

    order->items = malloc(order->itemCount * sizeof(struct LineItem));

    if (order->items == NULL)
    {
        printf("Memory allocation failed.\n");
        return 0;
    }

    for (int i = 0; i < order->itemCount; i++)
    {
        printf("\nItem %d\n", i + 1);

        readText("Item Name: ", order->items[i].itemName,
                 sizeof(order->items[i].itemName));

        order->items[i].quantity =
            readWhole("Quantity: ", 1, 100000);

        order->items[i].unitPrice =
            readNumber("Unit Price: ", 0, 100000000);

        order->items[i].lineTotal =
            order->items[i].quantity * order->items[i].unitPrice;
    }

    order->taxRate = readNumber("Tax rate (%): ", 0, 100);

    return 1;
}

void computeTotals(struct Order *order)
{
    order->subtotal = 0;

    for (int i = 0; i < order->itemCount; i++)
        order->subtotal += order->items[i].lineTotal;

    order->taxAmount = order->subtotal * order->taxRate / 100;

    order->grandTotal = order->subtotal + order->taxAmount;
}

void writeInvoice(FILE *file, struct Order order)
{
    fprintf(file, "==================== INVOICE ====================\n");
    fprintf(file, "Order ID : %d\n", order.orderId);

    fprintf(file, "Date     : %02d/%02d/%04d\n",
            order.date.day, order.date.month, order.date.year);

    fprintf(file, "Customer : %s\n", order.customer.name);
    fprintf(file, "Phone    : %s\n", order.customer.phone);
    fprintf(file, "Address  : %s\n\n", order.customer.address);

    fprintf(file, "%-20s %5s %10s %12s\n",
            "Item", "Qty", "Price", "Total");

    for (int i = 0; i < order.itemCount; i++)
    {
        fprintf(file, "%-20s %5d %10.2f %12.2f\n",
                order.items[i].itemName,
                order.items[i].quantity,
                order.items[i].unitPrice,
                order.items[i].lineTotal);
    }

    fprintf(file, "-------------------------------------------------\n");
    fprintf(file, "%-37s %12.2f\n", "Subtotal", order.subtotal);
    fprintf(file, "Tax (%.2f%%): %.2f\n",
            order.taxRate, order.taxAmount);

    fprintf(file, "%-37s %12.2f\n",
            "Grand Total", order.grandTotal);
}

void exportInvoice(struct Order order)
{
    char fileName[40];

    sprintf(fileName, "invoice_%d.txt", order.orderId);

    FILE *file = fopen(fileName, "w");

    if (file == NULL)
    {
        printf("Unable to save invoice.\n");
        return;
    }

    writeInvoice(file, order);

    fclose(file);

    printf("\nInvoice saved to %s\n", fileName);
}

int main()
{
    struct Order order;

    if (!readOrder(&order))
        return 1;

    computeTotals(&order);

    writeInvoice(stdout, order);

    exportInvoice(order);

    free(order.items);

    return 0;
}
