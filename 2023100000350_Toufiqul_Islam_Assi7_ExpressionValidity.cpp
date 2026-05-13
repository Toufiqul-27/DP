#include <bits/stdc++.h>
using namespace std;

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}
bool isOperand(char c) {
    return (c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9');
}

bool isValidExpression(string expr) {
    stack<char> st;
    int n = expr.size();
    for (int i = 0; i < n; i++) {
        char ch = expr[i];
        if (ch == ' ') continue;
        if (ch=='('||ch=='['||ch=='{') st.push(ch);
        else if (ch==')'||ch==']'||ch=='}') {
            if (st.empty()) return false;
            char top = st.top(); st.pop();
            if ((ch==')'&&top!='(')||(ch==']'&&top!='[')||(ch=='}'&&top!='{'))
                return false;
        }
        else if (isOperator(ch)) {
            if (i == 0 || i == n-1) return false;
            int prev = i-1;
            while (prev>=0 && expr[prev]==' ') prev--;
            if (prev>=0 && (isOperator(expr[prev])||
                expr[prev]=='('||expr[prev]=='['||expr[prev]=='{'))
                return false;
        }
        else if (!isOperand(ch)) return false;
    }
    return st.empty();
}

int main() {
    string expr;
    cout << "Enter arithmetic expression: ";
    getline(cin, expr);

    cout << "\nExpression : \"" << expr << "\"\n";
    cout << "Result     : "
         << (isValidExpression(expr) ? "VALID" : "INVALID") << "\n";

    return 0;
}