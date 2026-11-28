#include <iostream>
#include <iomanip>
#include <limits>
#include <string>
using namespace std;

double readSaleAmount()
{
    double amount;
    bool valid = false;

    while (!valid)
    {
        cout << "Enter sale amount ($BZ): ";
        cin >> amount;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Invalid entry! Sale amount must be greater than $BZ 0.00." << endl;
        }
        else if (amount <= 0)
        {
            cout << "[ERROR] Invalid entry! Sale amount must be greater than $BZ 0.00." << endl;
        }
        else
        {
            valid = true;
        }
    }

    return amount;
}

int readCategory()
{
    int category = 0;
    bool valid = false;

    cout << endl;
    cout << "Select Category:" << endl;
    cout << "  [1] Grocery & Produce" << endl;
    cout << "  [2] Beverages & Snacks" << endl;
    cout << "  [3] General Merchandise" << endl;

    while (!valid)
    {
        cout << "Enter category choice (1-3): ";
        cin >> category;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Invalid category! Please choose 1, 2, or 3." << endl;
        }
        else if (category < 1 || category > 3)
        {
            cout << "[ERROR] Invalid category! Please choose 1, 2, or 3." << endl;
        }
        else
        {
            valid = true;
        }
    }

    return category;
}

char readYesNo()
{
    char answer;
    bool valid = false;

    while (!valid)
    {
        cout << endl << "Do you want to enter another transaction? (y/n): ";
        cin >> answer;

        if (answer == 'y' || answer == 'Y' || answer == 'n' || answer == 'N')
        {
            valid = true;
        }
        else
        {
            cout << "[ERROR] Please enter y or n." << endl;
        }
    }

    return answer;
}

int readMenuChoice()
{
    int choice = 0;
    bool valid = false;

    while (!valid)
    {
        cout << "Enter choice (1-4): ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Invalid choice! Please enter a number from 1 to 4." << endl;
        }
        else if (choice < 1 || choice > 4)
        {
            cout << "[ERROR] Invalid choice! Please enter a number from 1 to 4." << endl;
        }
        else
        {
            valid = true;
        }
    }

    return choice;
}

void printCategoryRow(string name, int count, double subtotal, double totalRevenue)
{
    double share = (subtotal / totalRevenue) * 100;

    cout << left << setw(22) << name
         << right << setw(5) << count
         << "   $BZ " << setw(6) << subtotal
         << setw(10) << share << "%" << endl;
}

void printSnapshot(int totalCount, double totalRevenue, double highest, double lowest)
{
    cout << endl;
    cout << "=====================================================" << endl;
    cout << "                 SHIFT SNAPSHOT" << endl;
    cout << "=====================================================" << endl;

    if (totalCount == 0)
    {
        cout << "No transactions recorded today." << endl;
    }
    else
    {
        double average = totalRevenue / totalCount;

        cout << "Total Transactions Processed: " << totalCount << endl;
        cout << "Gross Revenue Collected:      $BZ " << totalRevenue << endl;
        cout << "Average Transaction Size:     $BZ " << average << endl;
        cout << "Peak Transaction (Highest):   $BZ " << highest << endl;
        cout << "Base Transaction (Lowest):    $BZ " << lowest << endl;
    }

    cout << "=====================================================" << endl;
}

void printFinalReport(int totalCount, double totalRevenue, double highest, double lowest,
                      int groceryCount, double groceryTotal,
                      int beverageCount, double beverageTotal,
                      int generalCount, double generalTotal)
{
    double average = totalRevenue / totalCount;

    cout << endl;
    cout << "=====================================================" << endl;
    cout << "          END-OF-DAY SALES AUDIT REPORT" << endl;
    cout << "=====================================================" << endl;
    cout << "Total Transactions Processed: " << totalCount << endl;
    cout << "Gross Revenue Collected:      $BZ " << totalRevenue << endl;
    cout << "Average Transaction Size:     $BZ " << average << endl;
    cout << "-----------------------------------------------------" << endl;
    cout << "Peak Transaction (Highest):   $BZ " << highest << endl;
    cout << "Base Transaction (Lowest):    $BZ " << lowest << endl;
    cout << "=====================================================" << endl;
    cout << "               CATEGORY BREAKDOWN" << endl;
    cout << "=====================================================" << endl;
    cout << left << setw(22) << "Category"
         << right << setw(5) << "Count"
         << "     Subtotal" << "     Share" << endl;
    cout << "-----------------------------------------------------" << endl;

    printCategoryRow("Grocery & Produce", groceryCount, groceryTotal, totalRevenue);
    printCategoryRow("Beverages & Snacks", beverageCount, beverageTotal, totalRevenue);
    printCategoryRow("General Merchandise", generalCount, generalTotal, totalRevenue);

    cout << "=====================================================" << endl;
    cout << "Shift reconciliation completed successfully." << endl;
    cout << "Have a safe evening!" << endl;
}

int main()
{
    int totalCount = 0;
    int groceryCount = 0;
    int beverageCount = 0;
    int generalCount = 0;

    double totalRevenue = 0;
    double groceryTotal = 0;
    double beverageTotal = 0;
    double generalTotal = 0;
    double highest = 0;
    double lowest = 0;

    int choice;
    bool running = true;

    cout << fixed << setprecision(2);

    cout << "=====================================================" << endl;
    cout << "      BELIZE TRADING CO. - DAILY SALES ANALYZER" << endl;
    cout << "=====================================================" << endl;
    cout << "Shift Location: San Ignacio Branch" << endl;
    cout << "Currency: Belize Dollars (BZ$)" << endl;

    while (running)
    {
        cout << endl;
        cout << "MAIN MENU:" << endl;
        cout << "  1. Record a New Sale Transaction" << endl;
        cout << "  2. View Shift Snapshot (Interim Totals)" << endl;
        cout << "  3. Close Shift & Print Daily Audit" << endl;
        cout << "  4. Exit Without Saving" << endl;
        choice = readMenuChoice();

        if (choice == 1)
        {
            char another = 'y';

            while (another == 'y' || another == 'Y')
            {
                cout << endl;
                cout << "--- Record Sale #" << totalCount + 1 << " ---" << endl;

                double amount = readSaleAmount();
                int category = readCategory();

                totalCount++;
                totalRevenue += amount;

                if (totalCount == 1)
                {
                    highest = amount;
                    lowest = amount;
                }
                else
                {
                    if (amount > highest)
                    {
                        highest = amount;
                    }
                    if (amount < lowest)
                    {
                        lowest = amount;
                    }
                }

                string categoryName;

                if (category == 1)
                {
                    groceryCount++;
                    groceryTotal += amount;
                    categoryName = "Grocery & Produce";
                }
                else if (category == 2)
                {
                    beverageCount++;
                    beverageTotal += amount;
                    categoryName = "Beverages & Snacks";
                }
                else
                {
                    generalCount++;
                    generalTotal += amount;
                    categoryName = "General Merchandise";
                }

                cout << ">>> Sale of $BZ " << amount << " recorded under " << categoryName << "." << endl;

                another = readYesNo();
            }

            cout << endl;
            cout << "Returning to Main Menu..." << endl;
        }
        else if (choice == 2)
        {
            printSnapshot(totalCount, totalRevenue, highest, lowest);
        }
        else if (choice == 3)
        {
            if (totalCount == 0)
            {
                cout << endl;
                cout << "No transactions recorded today." << endl;
            }
            else
            {
                printFinalReport(totalCount, totalRevenue, highest, lowest,
                                 groceryCount, groceryTotal,
                                 beverageCount, beverageTotal,
                                 generalCount, generalTotal);
                running = false;
            }
        }
        else
        {
            cout << endl;
            cout << "Exiting program without saving. Goodbye!" << endl;
            running = false;
        }
    }

    return 0;
}