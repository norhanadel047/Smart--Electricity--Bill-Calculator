#include <iostream>
#include <iomanip>
#include <string>

using namespace std;

// ثوابت أسعار الشرائح والرسوم الثابتة
const double RATE_TIER_1 = 0.68;      // أول 50 وحدة
const double RATE_TIER_2 = 0.78;      // من 51 إلى 100 وحدة
const double RATE_TIER_3 = 0.95;      // من 101 إلى 200 وحدة
const double RATE_TIER_4 = 1.55;      // أكثر من 200 وحدة
const double HIGH_USAGE_LIMIT = 200.0;
const double SERVICE_FEE = 10.0;      // رسوم خدمة ثابتة

// دالة مساعدة لأخذ رقم موجب بأمان مع إعادة المحاولة عند الخطأ
double readPositiveDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0.0) {
            return value;
        }
        cout << "Invalid input! Please enter a number greater than 0.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// دالة مساعدة لأخذ عدد صحيح موجب بأمان
int readPositiveInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value > 0) {
            return value;
        }
        cout << "Invalid input! Please enter a valid positive integer.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}

// دالة لحساب الفاتورة وتحديد حالة الاستهلاك
double calculateBill(double units, bool isCommercial, string& statusMessage) {
    double energyCharge = 0.0;

    // شروط متداخلة (Nested if / else if) لحساب الشرائح
    if (units <= 50.0) {
        energyCharge = units * RATE_TIER_1;
    }
    else if (units <= 100.0) {
        energyCharge = (50.0 * RATE_TIER_1) + ((units - 50.0) * RATE_TIER_2);
    }
    else if (units <= 200.0) {
        energyCharge = (50.0 * RATE_TIER_1) + (50.0 * RATE_TIER_2) + ((units - 100.0) * RATE_TIER_3);
    }
    else {
        energyCharge = (50.0 * RATE_TIER_1) + (50.0 * RATE_TIER_2) + (100.0 * RATE_TIER_3) + ((units - 200.0) * RATE_TIER_4);
    }

    // حساب إضافي: رسوم خدمة + زيادة 15% إذا كان تجارياً واستهلاكه مرتفعاً (دمج && و ||)
    double totalBill = energyCharge + SERVICE_FEE;
    if ((isCommercial && units > HIGH_USAGE_LIMIT) || units > 500.0) {
        totalBill = totalBill * 1.15;
    }

    // تحديد رسالة القرار / الحالة بناءً على الاستهلاك
    if (units <= 100.0) {
        statusMessage = "Low / Economical Consumption";
    }
    else if (units <= HIGH_USAGE_LIMIT) {
        statusMessage = "Moderate Consumption";
    }
    else {
        statusMessage = "High Consumption Alert";
    }

    return totalBill;
}

int main() {
    int choice = 0;
    string subscriberName = "General Subscriber";
    bool isCommercial = false;
    double lastUnits = 0.0;
    double lastBill = 0.0;
    string lastStatus = "No bill calculated yet";

    cout << "====================================================\n";
    cout << "      WELCOME TO ELECTRICITY BILL CALCULATOR        \n";
    cout << "====================================================\n";

    do {
        cout << "\n--- MAIN MENU ---\n";
        cout << "1. Calculate Single Electricity Bill\n";
        cout << "2. Calculate Bills for Multiple Subscribers (For Loop)\n";
        cout << "3. View Last Bill Summary & Tariff Rates\n";
        cout << "4. Exit\n";
        cout << "Enter your choice (1-4): ";

        if (!(cin >> choice)) {
            cout << "Invalid input! Please enter a number between 1 and 4.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        switch (choice) {
        case 1: {
            cin.ignore(10000, '\n');
            cout << "Enter subscriber name: ";
            getline(cin, subscriberName);

            char accountType;
            while (true) {
                cout << "Account type - Residential (R) or Commercial (C): ";
                cin >> accountType;
                if (accountType == 'R' || accountType == 'r') {
                    isCommercial = false;
                    break;
                }
                else if (accountType == 'C' || accountType == 'c') {
                    isCommercial = true;
                    break;
                }
                else {
                    cout << "Invalid choice! Enter R or C.\n";
                    cin.clear();
                    cin.ignore(10000, '\n');
                }
            }

            lastUnits = readPositiveDouble("Enter electricity consumption units (kWh): ");
            lastBill = calculateBill(lastUnits, isCommercial, lastStatus);

            cout << "\n================ BILL DETAILS ================\n";
            cout << "Subscriber : " << subscriberName << "\n";
            cout << "Account    : " << (isCommercial ? "Commercial" : "Residential") << "\n";
            cout << "Consumption: " << fixed << setprecision(2) << lastUnits << " Units\n";
            cout << "Status     : " << lastStatus << "\n";
            cout << "Total Bill : " << fixed << setprecision(2) << lastBill << " EGP\n";
            cout << "==============================================\n";
            break;
        }

        case 2: {
            int count = readPositiveInt("How many subscribers do you want to calculate? ");
            double batchTotal = 0.0;

            for (int i = 1; i <= count; ++i) {
                cout << "\n--- Subscriber #" << i << " ---\n";
                double u = readPositiveDouble("Enter consumption units: ");
                string st;
                double b = calculateBill(u, false, st);
                batchTotal += b;

                cout << "Bill #" << i << ": " << fixed << setprecision(2) << b << " EGP (" << st << ")\n";
            }

            cout << "\nTotal for " << count << " subscribers: " << fixed << setprecision(2) << batchTotal << " EGP\n";
            break;
        }

        case 3: {
            cout << "\n--- LAST BILL SUMMARY ---\n";
            cout << "Subscriber : " << subscriberName << "\n";
            cout << "Consumption: " << fixed << setprecision(2) << lastUnits << " Units\n";
            cout << "Status     : " << lastStatus << "\n";
            cout << "Total Bill : " << fixed << setprecision(2) << lastBill << " EGP\n";
            cout << "\n--- TARIFF RATES (EGP/Unit) ---\n";
            cout << "1 - 50 Units   : " << RATE_TIER_1 << "\n";
            cout << "51 - 100 Units : " << RATE_TIER_2 << "\n";
            cout << "101 - 200 Units: " << RATE_TIER_3 << "\n";
            cout << "Above 200 Units: " << RATE_TIER_4 << "\n";
            cout << "Service Fee    : " << SERVICE_FEE << " EGP\n";
            break;
        }

        case 4:
            cout << "\nExiting program. Thank you for using Electricity Bill Calculator!\n";
            break;

        default:
            cout << "Invalid menu option! Please select a number from 1 to 4.\n";
            break;
        }

    } while (choice != 4);

    return 0;
}