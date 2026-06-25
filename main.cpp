
#include <iostream>
#include <vector>
using namespace std;

void printLine(int x) {
    string sh;
    x = 3 * (x + 3);
    for (int i = 0; i < x; i++) {
        sh += "-";
    }
    cout << sh << endl;
}

int main() {
    int variableNo;
    vector<char> variables;
    cout << "Enter the number of Variables: ";
    cin >> variableNo;
    cout << "Variables: ";
    for (int i = 0; i < variableNo; i++) {
        char v;
        cin >> v;
        variables.push_back(v);
    }
    int mintermNo;
    vector<int> minterms;
    cout << "Enter the number of Minterms: ";
    cin >> mintermNo;
    cout << "Minterms: ";
    for (int i = 0; i < mintermNo; i++) {
        int v;
        cin >> v;
        minterms.push_back(v);
    }
    // Truth Table
    cout << "\n--Truth Table--" << endl;
    printLine(variableNo);
    for (int i = 0; i < variableNo; i++) {
        cout << "  " << variables[i];
    }
    cout << "  |  F" << endl;
    printLine(variableNo);
    // int a = x << y means a = x * pow(2, y)
    // instead of using pow(2, y), 1 << y helps in time complexity as we are dealing with bitwise operations only
    // << works for bitwise operations
    const int rows = 1 << variableNo;
    for (int row = 0; row < rows; row++) {
        int arr[variableNo];
        int temp = row;
        for (int i = 0; i < variableNo; i++) {
            arr[variableNo - i - 1] = temp % 2;
            temp /= 2;
        }
        for (int i = 0; i < variableNo; i++) {
            cout << "  " <<  arr[i];
        }
        cout << "  |  ";
        if (ranges::find(minterms, row) != minterms.end())     cout << 1 << endl;
        else cout << 0 << endl;
    }
    printLine(variableNo);

    return 0;
}

