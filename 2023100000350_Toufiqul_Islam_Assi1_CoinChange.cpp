#include <bits/stdc++.h>
using namespace std;

int countWays(vector<int>& coins, int amount) {

    vector<int> dp(amount + 1, 0);

    
    dp[0] = 1;

    
    for (int coin : coins) {

        for (int i = coin; i <= amount; i++) {

            dp[i] += dp[i - coin];
        }
    }

    return dp[amount];
}

int main() {

    int n, amount;

    
     cout << "Enter number of coins: ";
    cin >> n;

    vector<int> coins(n);

    
    cout << "Enter coin values: ";

    for (int i = 0; i < n; i++) {
        cin >> coins[i];
    }

    cout << "Enter target amount: ";
    cin >> amount;

    
     int ways = countWays(coins, amount);

    
    cout << "Total number of ways: " << ways << endl;

    return 0;
}