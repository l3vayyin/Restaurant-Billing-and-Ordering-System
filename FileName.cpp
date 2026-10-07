#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

const int days = 7; 
string daysOfWeek[days] = { "Monday   ", "Tuesday  ", "Wednesday", "Thursday ", "Friday   ", "Saturday ", "Sunday   " };
double dailySales[days] = { 0 }; 
int currentDay = 0; 

struct PopularMenu {
    string name;
    int code;
};


void displayMenu( string menus[4][5]);
void displayFamousMenu(PopularMenu famousMenu[], int size);
void saveSalesByDay(double& total); // Pass by reference
void showWeeklySalesGraph();
void switchToNextDay(int& day); // Pass by reference
int login();
double calculateBill(int food[], int quantities[], int amount);
double calculateTax(double sum); // Pass by value
double recognizeMember(double charge);
void displayReceipt(int food[], int quantities[], int amount, double total, double memberTotal, double tax);
void displayReceiptCashier(int food[], int quantities[], int amount, double total, double memberTotal, double tax, string Cname);

int main() {
    int count = 0;
    int who, code;
    double taxes = 0, memberPrice = 0, price = 0;
    int foodSelection[100], quantities[100];
    char recommendChoice;
    int managerChoice;
    string nameCashier;

    string menus[4][5] = {
        {"Honey Butter Chicken        | 00    | RM14.50", "Crispy Shrimp Roll          | 01    | RM17.80", "Lobster Grilled Cheese      | 02    | RM69.90", "Shark Fin Soup              | 03    | RM42.90", "Santanese Crab              | 04    | RM32.80"},
        {"Mac n Cheese                | 10    | RM18.80", "Beef Lasagna                | 11    | RM22.80", "Spaghetti Bolognese Deluxe  | 12    | RM22.80", "Spaghetti Aglio Olio        | 13    | RM22.80", "Carbonara De Pasta          | 14    | RM22.80"},
        {"Creme Brulee                | 20    | RM12.90", "Tiramisu Marose             | 21    | RM 8.90", "Chocolate Fondant WaterFALL | 22    | RM17.80", "Lavender Honey Cheesecake   | 23    | RM12.80", "Passion Fruit Pavlova       | 24    | RM16.20"},
        {"Watermelon Breeze           | 30    | RM12.20", "Sky Juice                   | 31    | RM 2.00", "Rose Lemonade               | 32    | RM 8.90", "Frozen Mango Lassi          | 33    | RM14.50", "Peach Iced Tea              | 34    | RM 6.80"}
    };

    PopularMenu famousMenu[5] = {
         {"Honey Butter Chicken      ", 00},
         {"Spaghetti Bolognese Deluxe", 02},
         {"Lobster Grilled Cheese    ", 02},
         {"Passion Fruit Pavlova     ", 24},
         {"Frozen Mango Lassi        ", 33}
    };

    do {
        who = login();

        if (who == 1) { // Manager
            do {
                cout << "1. Show Weekly Sales Graph\n2. Switch to Next Day\n3. Exit\n\nEnter your choice: ";
                cin >> managerChoice;

                if (managerChoice == 1) {
                    showWeeklySalesGraph();
                }
                else if (managerChoice == 2) {
                    switchToNextDay(currentDay);
                    break;
                   
                }
                else
                    break;
            } while (managerChoice != 3);
        }

        else if (who == 3) { // Customer
            cout << "\t\t\t\tWELCOME TO C++afe!\t\t\t\t\n\n";
            displayMenu(menus);
            cout << "Would you like recommendations for popular items? (y/n): ";
            cin >> recommendChoice;

            if (recommendChoice == 'y') {
                displayFamousMenu(famousMenu, 5);
            }
            count = 0;
            do {

                cout << "Enter the menu code (99 to exit): ";
                cin >> code;

                if (code != 99) {
                    foodSelection[count] = code;

                    cout << "Enter the quantity: ";
                    cin >> quantities[count];
                    count++;
                }

            } while (code != 99);

            price = calculateBill(foodSelection, quantities, count);
            memberPrice = recognizeMember(price);
            taxes = calculateTax(memberPrice);

            displayReceipt(foodSelection, quantities, count, price, memberPrice, taxes);
            saveSalesByDay(taxes);

        }

        else if (who == 2) { // Cashier

            cout << "Enter your name: ";
            cin >> nameCashier;
            cout << "Welcome, " << nameCashier << "!\n";
            displayReceiptCashier(foodSelection, quantities, count, price, memberPrice, taxes, nameCashier);

        }

        else if (who == 4)
            break;

        else
            cout << "Invalid. Try again.\n";

    } while (who != 4);
    return 0;
}

// Function Definitions
void displayMenu( string menus[4][5]) { //okay
    cout << "\t-Menu-\t\t     -Code-    -Price-\n";
    for (int i = 0; i < 5; i++) cout << menus[0][i] << endl;
    cout << endl;
    for (int i = 0; i < 5; i++) cout << menus[1][i] << endl;
    cout << endl;
    for (int i = 0; i < 5; i++) cout << menus[2][i] << endl;
    cout << endl;
    for (int i = 0; i < 5; i++) cout << menus[3][i] << endl;
    cout << endl;
}

void displayFamousMenu(PopularMenu famousMenu[], int size) {//okay
    cout << "\n\n\t-Popular Menu- " << endl;
    for (int i = 0; i < size; i++) {
        cout << i + 1 << ". " << famousMenu[i].name
            << " | " << setw(2) << setfill('0') << famousMenu[i].code << endl;
    }
    cout << endl;
}

int login() {//okay
    int username;
    string password;

    cout << "---------------------------------------------------------------------------------\n";
    cout << "Log in as\n1. Manager\n2. Cashier\n3. Customer\n4. Exit\n: ";
    cin >> username;
    cout << "---------------------------------------------------------------------------------\n";

    if (username == 1 || username == 2) {
        cout << "Enter password: ";
        cin >> password;
        if ((username == 1 && password == "manager") || (username == 2 && password == "cashier")) {
            cout << "Login successful\n\n";
        }
        else {
            cout << "Incorrect password\n";
            username = 0;
        }
    }
    return username;
}



double recognizeMember(double charge) {//okay
    char choice;
    double cost;

    cout << "\nAre you a member of C++afe? (y/n): \n";
    cin >> choice;

    if (choice == 'y')
        cost = charge - (0.15 * charge);
    else
        cost = charge;

    return cost;
}

double calculateTax(double sum) {//okay
    double tax = 0;
    tax = sum + (sum * 0.06);
    return tax;
}


void saveSalesByDay(double& total) {//okay
    dailySales[currentDay] += total;

    ofstream salesFile("weekly_sales.txt");
    for (int i = 0; i < days; i++) {
        salesFile << daysOfWeek[i] << ": RM " << dailySales[i] << endl;
    }
    salesFile.close();
}

void showWeeklySalesGraph() {//kiv
    cout << "\n--- Weekly Sales Report ---\n";
    for (int i = 0; i < days; i++) {
        cout << daysOfWeek[i] << ": RM " << dailySales[i] << "   | ";
        for (int j = 0; j < dailySales[i] / 10; j++) {
            cout << "*";
        }
        cout << endl;
    }
}

void switchToNextDay(int& day) {//okay
    day = (day + 1) % days;
    cout << "Day switched to: " << daysOfWeek[day] << endl;
}

double calculateBill(int food[], int quantities[], int amount) {//okay
    double total = 0;

    for (int i = 0; i < amount; i++) {
        switch (food[i]) {
        case 00:
            total += 14.50 * quantities[i];
            break;
        case 01:
            total += 17.80 * quantities[i];
            break;
        case 02:
            total += 69.90 * quantities[i];
            break;
        case 03:
            total += 42.90 * quantities[i];
            break;
        case 04:
            total += 32.80 * quantities[i];
            break;
        case 10:
            total += 18.80 * quantities[i];
            break;
        case 11:
            total += 22.80 * quantities[i];
            break;
        case 12:
            total += 22.80 * quantities[i];
            break;
        case 13:
            total += 22.80 * quantities[i];
            break;
        case 14:
            total += 22.80 * quantities[i];
            break;
        case 20:
            total += 12.90 * quantities[i];
            break;
        case 21:
            total += 8.90 * quantities[i];
            break;
        case 22:
            total += 17.80 * quantities[i];
            break;
        case 23:
            total += 12.80 * quantities[i];
            break;
        case 24:
            total += 16.20 * quantities[i];
            break;
        case 30:
            total += 12.20 * quantities[i];
            break;
        case 31:
            total += 2.00 * quantities[i];
            break;
        case 32:
            total += 8.90 * quantities[i];
            break;
        case 33:
            total += 14.50 * quantities[i];
            break;
        case 34:
            total += 6.80 * quantities[i];
            break;
        default:
            cout << "Invalid code!" << endl;
            break;
        }
    }

    return total;
}

void displayReceipt(int food[], int quantities[], int amount, double total, double memberTotal, double tax) {//okay + adjust sikit nanti
    cout << "\n----------------------- Receipt -----------------------\n";
    cout << "Item Description\tName\t\t\t\tQuantity\tPrice per item\n";

    for (int i = 0; i < amount; i++) {
        cout << "Item " << food[i] << "\t\t";// << quantities[i] << "\t\t";

        switch (food[i]) {
        case 00:
            cout << "\tHoney Butter Chicken        " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 14.50";
            break;
        case 01:
            cout << "\tCrispy Shrimp Roll          " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 17.80";
            break;
        case 02:
            cout << "\tLobster Grilled Cheese      " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 69.90";
            break;
        case 03:
            cout << "\tShark Fin Soup              " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 42.90";
            break;
        case 04:
            cout << "\tSantanese Crab              " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 32.80";
            break;
        case 10:
            cout << "\tMac n Cheese                " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 18.80";
            break;
        case 11:
            cout << "\tBeef Lasagna                " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 22.80";
            break;
        case 12:
            cout << "\tSpaghetti Bolognese Deluxe  " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM  22.80";
            break;
        case 13:
            cout << "\tSpaghetti Aglio Olio        " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 22.80";
            break;
        case 14:
            cout << "\tCarbonara De Pasta          " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 22.80";
            break;
        case 20:
            cout << "\tCreme Brulee                " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 12.90";
            break;
        case 21:
            cout << "\tTiramisu Marose             " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 8.90";
            break;
        case 22:
            cout << "\tChocolate Fondant WaterFALL " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 17.80";
            break;
        case 23:
            cout << "\tLavender Honey Cheesecake   " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 12.80";
            break;
        case 24:
            cout << "\tPassion Fruit Pavlova       " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 16.20";
            break;
        case 30:
            cout << "\tWatermelon Breeze           " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 12.20";
            break;
        case 31:
            cout << "\tSky Juice                   " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 2.00";
            break;
        case 32:
            cout << "\tRose Lemonade               " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 8.90";
            break;
        case 33:
            cout << "\tFrozen Mango Lassi          " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 14.50";
            break;
        case 34:
            cout << "\tPeach Iced Tea              " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 6.80";
            break;
        default:
            cout << "\tInvalid Item";
            break;
        }
        cout << endl;
    }

    cout << "\nTotal before tax: RM" << fixed << setprecision(2) << total << endl;
    cout << "Discounted total (if member): RM" << fixed << setprecision(2) << memberTotal << endl;
    cout << "Total with tax: RM" << fixed << setprecision(2) << tax << endl;
    cout << "\nThank you for your order!\n\n";
}

void displayReceiptCashier(int food[], int quantities[], int amount, double total, double memberTotal, double tax, string Cname) {
    int payment;
    cout << "\n----------------------- Receipt -----------------------\n";
    cout << "cashier: " << Cname << endl;

    cout << "Item Description\tName\t\t\t\tQuantity\tPrice per item\n";

    for (int i = 0; i < amount; i++) {
        cout << "Item " << food[i] << "\t\t";// << quantities[i] << "\t\t";

        switch (food[i]) {
        case 00:
            cout << "\tHoney Butter Chicken        " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 14.50";
            break;
        case 01:
            cout << "\tCrispy Shrimp Roll          " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 17.80";
            break;
        case 02:
            cout << "\tLobster Grilled Cheese      " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 69.90";
            break;
        case 03:
            cout << "\tShark Fin Soup              " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 42.90";
            break;
        case 04:
            cout << "\tSantanese Crab              " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 32.80";
            break;
        case 10:
            cout << "\tMac n Cheese                " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 18.80";
            break;
        case 11:
            cout << "\tBeef Lasagna                " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 22.80";
            break;
        case 12:
            cout << "\tSpaghetti Bolognese Deluxe  " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 22.80";
            break;
        case 13:
            cout << "\tSpaghetti Aglio Olio        " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 22.80";
            break;
        case 14:
            cout << "\tCarbonara De Pasta          " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 22.80";
            break;
        case 20:
            cout << "\tCreme Brulee                " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 12.90";
            break;
        case 21:
            cout << "\tTiramisu Marose             " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 8.90";
            break;
        case 22:
            cout << "\tChocolate Fondant WaterFALL " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 17.80";
            break;
        case 23:
            cout << "\tLavender Honey Cheesecake   " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 12.80";
            break;
        case 24:
            cout << "\tPassion Fruit Pavlova       " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 16.20";
            break;
        case 30:
            cout << "\tWatermelon Breeze           " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 12.20";
            break;
        case 31:
            cout << "\tSky Juice                   " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 2.00";
            break;
        case 32:
            cout << "\tRose Lemonade               " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 8.90";
            break;
        case 33:
            cout << "\tFrozen Mango Lassi          " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 14.50";
            break;
        case 34:
            cout << "\tPeach Iced Tea              " << "\t";
            cout << quantities[i] << "\t\t";
            cout << "RM 6.80";
            break;
        default:
            cout << "\tInvalid Item";
            break;
        }
        cout << endl;
    }

    cout << "\nTotal before tax: RM" << fixed << setprecision(2) << total << endl;
    cout << "Discounted total (if member): RM" << fixed << setprecision(2) << memberTotal << endl;
    cout << "Total with tax: RM" << fixed << setprecision(2) << tax << endl;
    cout << "\nSelect\n1. Payment Successful\n2. Payment Error\n:";
    cin >> payment;

    do {
        if (payment == 1) {
            cout << "Payment Success !\n";
            break;
        }
        else {
            cout << "Payment Fail. Try Again\n";
            cout << "\nSelect\n1. Payment Successful\n2. Payment Error\n:";
            cin >> payment;
            if (payment == 1) {
                cout << "Payment Success !\n";
            }
        }
    } while (payment != 1);
    cout << endl;

}