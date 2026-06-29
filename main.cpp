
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

vector<string> greyOrder(int bits) {
    if (bits == 1)  return {"0", "1"};
    else if (bits == 2)  return {"00", "01", "11", "10"};
    else return {"000", "001", "011", "010", "110", "111", "101", "100"};
}

void kmap(int variableNo, const vector<char>& variables, const vector<int>& minterms, const vector<int>& dontCares) {

    // 3 vars → 1 row-var, 2 col-vars. 4 vars → 2 row-vars, 2 col-vars.
    int rowBitsCount = variableNo / 2;
    int colBitsCount = variableNo - rowBitsCount;

    vector<string> rowOrder = greyOrder(rowBitsCount);
    vector<string> colOrder = greyOrder(colBitsCount);

    cout << "\n-----Karnaugh Map-----" << endl;

    // 1. Print top-left corner label layout (e.g., AB\CD)
    for (int i = 0; i < rowBitsCount; i++) cout << variables[i];
    cout << "\\";
    for (int i = rowBitsCount; i < variableNo; i++) cout << variables[i];
    cout << " | ";

    for (const auto& col : colOrder) cout << col << " | ";
    cout << endl;

    int rowIndex = 0;
    for (const auto & i : rowOrder) {
        cout << i;
        for (int k = rowBitsCount; k < variableNo; k++) cout << " ";
        cout << "  | ";

        /*
         * ============================================================================================
         * MINTERM INDEX MAPPING TABLE (Example: 3-Variable K-Map)
         * ============================================================================================
         * This table demonstrates how the direct mapping works by combining the loop
         * indices 'i' and 'j' via bitwise shifts, matching standard K-Map positioning:
         *
         *
         * ============================================================================================
         * * Row Index (i) | Col Index (j) | Gray Code (Row|Col) | Bitwise Math (i << 2) | j | MINTERM
         * ----------------+---------------+---------------------+-----------------------+-------------
         *         0       |       0       |      0 | 00         |       (0 << 2) | 0        |    0
         *         0       |       1       |      0 | 01         |       (0 << 2) | 1        |    1
         *         0       |       2       |      0 | 11         |       (0 << 2) | 2        |    2
         *         0       |       3       |      0 | 10         |       (0 << 2) | 3        |    3
         *         1       |       0       |      1 | 00         |       (1 << 2) | 0        |    4
         *         1       |       1       |      1 | 01         |       (1 << 2) | 1        |    5
         *         1       |       2       |      1 | 11         |       (1 << 2) | 2        |    6
         *         1       |       3       |      1 | 10         |       (1 << 2) | 3        |    7
         * ============================================================================================
         */

        for (int j = 0; j < colOrder.size(); j++) {

            int mintermValue = (rowIndex << colBitsCount) | j;
            string spacing(colOrder[j].length() - 1, ' ');

            if (ranges::find(minterms, mintermValue) != minterms.end()) {
                cout << spacing << "1" ;
            } else if (ranges::find(dontCares, mintermValue) != dontCares.end()) {
                cout << spacing << "x" ;
            } else {
                cout << spacing << " ";
            }
            cout << " | ";
        }
        cout << endl;
        rowIndex++;
    }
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

    int dontCareNo;
    vector<int> dontCares;
    cout << "Enter the number of Don't Cares: ";
    cin >> dontCareNo;
    if (dontCareNo > 0) {
        cout << "Don't Cares: ";
        for (int i = 0; i < dontCareNo; i++) {
            int v;
            cin >> v;
            dontCares.push_back(v);
        }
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
        vector<int> bits(variableNo);
        int temp = row;
        for (int i = 0; i < variableNo; i++) {
            bits[variableNo - i - 1]= temp % 2;
            temp /= 2;
        }
        for (int i = 0; i < variableNo; i++) {
            cout << "  " <<  bits[i];
        }
        cout << "  |  ";

        if      (ranges::find(minterms, row) != minterms.end())     cout << 1 << endl;
        else if (ranges::find(dontCares, row) != dontCares.end())   cout << "x" << endl;
        else                                                            cout << 0 << endl;
    }
    printLine(variableNo);

    kmap(variableNo, variables, minterms, dontCares);

    return 0;
}

