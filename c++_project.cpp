#include <iostream>
#include <string>
using namespace std;

struct Item {
    string name;
    string company;
    float price;
    int qty;
};

int main() {
    int n;
    string customerName;
    int memberPoints = 0;

    // Customer Info
    cout << "===== WELCOME TO OUR SHOP =====\n";
    cout << "Enter Customer Name: ";
    cin >> customerName;

    cout << "How many items? ";
    cin >> n;

    Item items[10];
    float total = 0;

    // Input items
    for (int i = 0; i < n; i++) {
        cout << "\n--- Item " << i+1 << " ---\n";
        cout << "Item name: ";
        cin >> items[i].name;
        cout << "Company name: ";
        cin >> items[i].company;
        cout << "Price: Rs. ";
        cin >> items[i].price;
        cout << "Quantity: ";
        cin >> items[i].qty;
    }

    // Calculate subtotal
    for (int i = 0; i < n; i++)
        total += items[i].price * items[i].qty;

    // Discount Coupon
    string coupon;
    float discount = 0;
    cout << "\nEnter Coupon Code (or 0 to skip): ";
    cin >> coupon;

    if (coupon == "SAVE10")       discount = total * 0.10;
    else if (coupon == "SAVE20")  discount = total * 0.20;
    else if (coupon == "FLAT50")  discount = 50;
    else if (coupon != "0")       cout << "Invalid coupon!\n";

    float afterDiscount = total - discount;
    float gst = afterDiscount * 0.18;
    float grandTotal = afterDiscount + gst;

    // Payment Method
    int payChoice;
    float paid = 0, change = 0;
    cout << "\nPayment Method:\n";
    cout << "1. Cash\n2. UPI\n3. Card\n";
    cout << "Enter choice: ";
    cin >> payChoice;

    string payMethod;
    if (payChoice == 1) {
        payMethod = "Cash";
        float totalPaid = 0;   // NEW - tracks total cash given

        while (true) {         // NEW - keeps asking until enough
            cout << "Enter amount paid: Rs. ";
            cin >> paid;
            totalPaid += paid;
            change = totalPaid - grandTotal;

            if (change < 0) {
                cout << "\n!! Insufficient Amount !!\n";
                cout << "You paid   : Rs. " << totalPaid << "\n";
                cout << "Total bill : Rs. " << grandTotal << "\n";
                cout << "Still need : Rs. " << -change << "\n\n";
            } else {
                break;         // enough paid, continue to bill
            }
        }
        paid = totalPaid;      // NEW - save total paid amount

    } else if (payChoice == 2) {
        payMethod = "UPI";
        paid = grandTotal;
    } else {
        payMethod = "Card";
        paid = grandTotal;
    }

    // Member Points (1 point per Rs.100 spent)
    memberPoints = grandTotal / 100;

    // Print Bill
    cout << "\n========== BILL ==========\n";
    cout << "Customer  : " << customerName << "\n";
    cout << "--------------------------\n";
    cout << "Items Purchased:\n";
    for (int i = 0; i < n; i++) {
        float sub = items[i].price * items[i].qty;
        cout << "\n  " << items[i].name
             << " (" << items[i].company << ")\n";
        cout << "  Qty: " << items[i].qty
             << " x Rs." << items[i].price
             << " = Rs." << sub << "\n";
    }
    cout << "--------------------------\n";
    cout << "Subtotal  : Rs. " << total << "\n";
    if (discount > 0)
        cout << "Discount  : Rs. " << discount << "\n";
    cout << "GST (18%) : Rs. " << gst << "\n";
    cout << "--------------------------\n";
    cout << "TOTAL     : Rs. " << grandTotal << "\n";
    cout << "Payment   : " << payMethod << "\n";
    if (payChoice == 1) {
        cout << "Paid      : Rs. " << paid << "\n";
        cout << "Change    : Rs. " << change << "\n";
    }
    cout << "--------------------------\n";
    cout << "Points Earned : " << memberPoints << " pts\n";
    cout << "==========================\n";
    cout << "Thank you, " << customerName << "! Visit again!\n";

    return 0;
}