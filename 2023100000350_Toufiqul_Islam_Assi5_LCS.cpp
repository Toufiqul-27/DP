#include <bits/stdc++.h>
using namespace std;

pair<int, string> lcs(string& s1, string& s2) {
    int m = s1.size(), n = s2.size();
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            if (s1[i-1] == s2[j-1])
                dp[i][j] = dp[i-1][j-1] + 1;
            else
                dp[i][j] = max(dp[i-1][j], dp[i][j-1]);

    string result = "";
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (s1[i-1] == s2[j-1]) { result += s1[i-1]; i--; j--; }
        else if (dp[i-1][j] > dp[i][j-1]) i--;
        else j--;
    }
    reverse(result.begin(), result.end());
    return {dp[m][n], result};
}

int main() {
    string s1, s2;

    cout << "Enter String 1: "; cin >> s1;
    cout << "Enter String 2: "; cin >> s2;

    pair<int, string> result = lcs(s1, s2);
    int len = result.first;
    string seq = result.second;

    cout << "\nString 1     : " << s1 << "\n";
    cout << "String 2     : " << s2 << "\n";
    cout << "LCS Length   : " << len << "\n";
    cout << "LCS Sequence : " << seq << "\n";

    return 0;
}