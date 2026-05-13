#include <bits/stdc++.h>
using namespace std;

int goldMine(vector<vector<int>>& gold) {

    int n = gold.size();
    int m = gold[0].size();

    vector<vector<int>> dp(n, vector<int>(m, 0));

    // Fill from right to left
    for (int j = m - 1; j >= 0; j--) {

        for (int i = 0; i < n; i++) {

            int right =
                (j == m - 1) ? 0 : dp[i][j + 1];

            int rightUp =
                (i == 0 || j == m - 1)
                ? 0
                : dp[i - 1][j + 1];

            int rightDown =
                (i == n - 1 || j == m - 1)
                ? 0
                : dp[i + 1][j + 1];

            dp[i][j] =
                gold[i][j] +
                max({right, rightUp, rightDown});
        }
    }

    int maxGold = 0;

    for (int i = 0; i < n; i++) {
        maxGold = max(maxGold, dp[i][0]);
    }

    return maxGold;
}

int main() {

    int rows, cols;

    cout << "Enter number of rows: ";
    cin >> rows;

    cout << "Enter number of columns: ";
    cin >> cols;

    vector<vector<int>> gold(
        rows,
        vector<int>(cols)
    );

    cout << "Enter gold values:\n";

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> gold[i][j];
        }
    }

    cout << "\nMaximum Gold = "
         << goldMine(gold)
         << "\n";

    return 0;
}