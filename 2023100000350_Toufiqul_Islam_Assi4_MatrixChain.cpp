#include <bits/stdc++.h>
using namespace std;

int matrixChain(vector<int>& dims) {
    int n = dims.size() - 1;
    vector<vector<int>> dp(n, vector<int>(n, 0));

    for (int l = 2; l <= n; l++) {
        for (int i = 0; i <= n - l; i++) {
            int j = i + l - 1;
            dp[i][j] = INT_MAX;
            for (int k = i; k < j; k++) {
                int cost = dp[i][k]
                         + dp[k + 1][j]
                         + dims[i] * dims[k+1] * dims[j+1];
                dp[i][j] = min(dp[i][j], cost);
            }
        }
    }
    return dp[0][n - 1];
}

int main() {
    int n;
    cout << "Enter number of matrices: ";
    cin >> n;

    vector<int> dims(n + 1);
    cout << "Enter " << n + 1 << " dimensions (d0 d1 ... dn): ";
    for (int i = 0; i <= n; i++) cin >> dims[i];

    cout << "\nMatrix dimensions:\n";
    for (int i = 0; i < n; i++)
        cout << "  Matrix " << i+1 << ": ("
             << dims[i] << "x" << dims[i+1] << ")\n";

    cout << "Min multiplications : " << matrixChain(dims) << "\n";

    return 0;
}