#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
using namespace std;

struct order
{
    int orderID;
    string customerName;
    int itemCount;
    double pricePerItem;
    double totalAmount;
};

int main()
{
    system("cls");
    vector<order> totalOrders;
    order ord;

    int orderNumber;

    cout << "Enter number of orders: ";
    cin >> orderNumber;

    for (int i = 0; i < orderNumber; i++)
    {
        cin.ignore();

        cout << "\nEnter customer name: ";
        getline(cin, ord.customerName);

        cout << "Enter order ID: ";
        cin >> ord.orderID;

        cout << "Enter number of items: ";
        cin >> ord.itemCount;

        cout << "Enter price per item: ";
        cin >> ord.pricePerItem;

        if (ord.itemCount <= 0 || ord.pricePerItem <= 0)
        {
            cout << "Invalid input! Items and price must be positive.\n";
            i--;
            continue;
        }

        ord.totalAmount = ord.itemCount * ord.pricePerItem;
        totalOrders.push_back(ord);
    }

    ofstream priorityFile("priority_orders.txt");

    if (priorityFile.is_open())
    {
        for (int i = 0; i < totalOrders.size(); i++)
        {
            if (totalOrders[i].totalAmount > 5000)
            {
                priorityFile << totalOrders[i].orderID << "|"
                             << totalOrders[i].customerName << "|"
                             << totalOrders[i].itemCount << "|"
                             << totalOrders[i].pricePerItem << "|"
                             << totalOrders[i].totalAmount << endl;
            }
        }
        priorityFile.close();
    }
    else
    {
        cerr << "Error opening file for writing!" << endl;
    }

    ifstream readPriorityFile("priority_orders.txt");

    if (readPriorityFile.is_open())
    {
        string line;
        cout << "\nPriority Orders (Total > 5000):\n";

        while (getline(readPriorityFile, line))
        {
            stringstream ss(line);
            int id, items;
            string name;
            double price, total;
            char separator;

            ss >> id >> separator;
            getline(ss, name, '|');
            ss >> items >> separator >> price >> separator >> total;

            cout << "\nOrder ID: " << id
                 << "\nCustomer Name: " << name
                 << "\nItems: " << items
                 << "\nPrice per Item: " << price
                 << "\nTotal Amount: " << total << endl;
        }
        readPriorityFile.close();
    }
    else
    {
        cerr << "Error opening file for reading!" << endl;
    }

    return 0;
}
