#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;

struct employeeRecord
{
    int empID;
    string empName;
    double monthlyPay;
};

int main()
{
    vector<employeeRecord> employeeVector;
    employeeRecord temp;

    int count;
    double limit;

    cout << "Enter total number of employees: ";
    cin >> count;

    cout << "Enter yearly salary limit: ";
    cin >> limit;

    for (int i = 0; i < count; i++)
    {
        cin.ignore();

        cout << "\nEmployee Name: ";
        getline(cin, temp.empName);

        cout << "Employee ID: ";
        cin >> temp.empID;

        cout << "Monthly Salary: ";
        cin >> temp.monthlyPay;

        employeeVector.push_back(temp);
    }

    ofstream writeFile("high_salary.txt");

    if (!writeFile)
    {
        cout << "File could not be opened for writing.\n";
        return 0;
    }

    for (int i = 0; i < employeeVector.size(); i++)
    {
        double annualPay = employeeVector[i].monthlyPay * 12;

        if (annualPay > limit)
        {
            writeFile << employeeVector[i].empID << ","
                      << employeeVector[i].empName << ","
                      << employeeVector[i].monthlyPay << ","
                      << annualPay << endl;
        }
    }

    writeFile.close();

    ifstream readFile("high_salary.txt");

    if (!readFile)
    {
        cout << "File could not be opened for reading.\n";
        return 0;
    }

    cout << "\nEmployees with salary greater than " << limit << ":\n";

    string row;
    while (getline(readFile, row))
    {
        stringstream ss(row);
        int id;
        string name;
        double monthly, yearly;
        char comma;

        ss >> id >> comma;
        getline(ss, name, ',');
        ss >> monthly >> comma >> yearly;

        cout << "\nID: " << id
             << "\nName: " << name
             << "\nMonthly Salary: " << monthly
             << "\nYearly Salary: " << yearly << endl;
    }

    readFile.close();
    return 0;
}
