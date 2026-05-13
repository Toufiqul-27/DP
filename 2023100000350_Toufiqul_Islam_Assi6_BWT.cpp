#include <bits/stdc++.h>
using namespace std;

pair<string, int> bwtEncode(string s) {
    s += '$';
    int n = s.size();

    vector<string> rotations;

    for (int i = 0; i < n; i++)
        rotations.push_back(s.substr(i) + s.substr(0, i));

    sort(rotations.begin(), rotations.end());

    string bwt = "";
    int originalRow = -1;

    for (int i = 0; i < n; i++) {
        bwt += rotations[i].back();
        if (rotations[i] == s)
            originalRow = i;
    }

    return {bwt, originalRow};
}

string bwtDecode(string bwt) {
    int n = bwt.size();
    vector<string> table(n, "");

    for (int iter = 0; iter < n; iter++) {
        for (int i = 0; i < n; i++)
            table[i] = bwt[i] + table[i];

        sort(table.begin(), table.end());
    }

    for (auto &row : table)
        if (row.back() == '$')
            return row.substr(0, row.size() - 1);

    return "";
}

int main() {
    string s;
    cout << "Enter string to encode: ";
    cin >> s;

    cout << "\nOriginal : " << s << "\n";

    pair<string, int> result = bwtEncode(s);

    string encoded = result.first;
    int row = result.second;

    cout << "BWT Encoded (with $) : " << encoded << "\n";
    cout << "Original at sorted row: " << row << "\n";
    cout << "BWT Decoded : " << bwtDecode(encoded) << "\n";

    return 0;
}