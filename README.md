# c-project-26011cseai0208
# Order & Line-Item Invoice System

## 1. Introduction
I developed this project using C programming. This project is used to generate invoices for customer orders by accepting customer details and item information.

## 2. Objective
The main objective of this project is to create an invoice system that automatically calculates item totals, subtotal, tax and grand total.

## 3. Features
- Accepts order ID and date.
- Accepts customer name, phone number and address.
- Allows multiple items in one order.
- Calculates individual item totals.
- Calculates subtotal and tax.
- Displays the final invoice.
- Saves the invoice in a text file.
- Validates dates and numerical inputs.

## 4. Concepts Used
- Structures
- Functions
- Pointers
- Dynamic Memory Allocation
- Loops
- Conditional Statements
- File Handling
- Input Validation

## 5. Software Used
- C Language
- MentorPick(Code)
- GitHub

## 6. How to Run
1. Open MentorPick Online C Editor.
2. Paste the C program.
3. Click Run.
4. Enter the order details.
5. Enter customer information.
6. Enter item names, quantities and prices.
7. Enter the tax rate.
8. View the generated invoice.

## 7. Sample Input
```text
100
24 12 2026
Rahul
9876543210
Hyderabad
2
Laptop
1
50000
Mouse
2
500
18
```

## 8. Sample Output
```text
==================== INVOICE ====================
Order ID : 100
Date     : 24/12/2026
Customer : Rahul
Phone    : 9876543210
Address  : Hyderabad

Item                   Qty      Price        Total
Laptop                   1   50000.00     50000.00
Mouse                    2     500.00      1000.00
-------------------------------------------------
Subtotal                                  51000.00
Tax (18.00%): 9180.00
Grand Total                               60180.00

Invoice saved to invoice_101.txt
```

## 9. Output File
The generated invoice is saved in a text file with the order ID as its filename.

Example: `invoice_101.txt`

## 10. Conclusion
Through this project, I learned how to use structures, functions, pointers, dynamic memory allocation and file handling in C programming. I also learned how to calculate order totals and generate invoices automatically.

## 11. Project Details
- **Project Number:** 54
- **Project Name:** Order & Line-Item Invoice System
