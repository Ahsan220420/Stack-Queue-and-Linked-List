#include <iostream>
#include <string>
#include <stack>

using namespace std;

class StackApplications {
private:
    int getPrecedence(char op) {
        if (op == '+' || op == '-') return 1;
        if (op == '*' || op == '/') return 2;
        if (op == '^') return 3;
        return 0;
    }

public:
    string reverseString(const string& inputStr) {
        stack<char> s;
        for (char ch : inputStr) {
            s.push(ch);
        }
        string reversedStr = "";
        while (!s.empty()) {
            reversedStr += s.top();
            s.pop();
        }
        return reversedStr;
    }

    string isBalanced(const string& expression) {
        stack<char> s;
        for (char ch : expression) {
            if (ch == '(' || ch == '{' || ch == '[') {
                s.push(ch);
            } else if (ch == ')' || ch == '}' || ch == ']') {
                if (s.empty()) return "Not Balanced";
                char top = s.top();
                if ((ch == ')' && top == '(') || 
                    (ch == '}' && top == '{') || 
                    (ch == ']' && top == '[')) {
                    s.pop();
                } else {
                    return "Not Balanced";
                }
            }
        }
        return s.empty() ? "Balanced" : "Not Balanced";
    }

    string infixToPostfix(const string& expression) {
        stack<char> s;
        string output = "";
        for (char ch : expression) {
            if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9')) {
                output += ch;
            } else if (ch == '(') {
                s.push(ch);
            } else if (ch == ')') {
                while (!s.empty() && s.top() != '(') {
                    output += s.top();
                    s.pop();
                }
                if (!s.empty()) s.pop();
            } else {
                while (!s.empty() && s.top() != '(' && getPrecedence(s.top()) >= getPrecedence(ch)) {
                    output += s.top();
                    s.pop();
                }
                s.push(ch);
            }
        }
        while (!s.empty()) {
            output += s.top();
            s.pop();
        }
        return output;
    }
};

int main() {
    StackApplications app;
    
    cout << app.reverseString("Hello") << endl;
    
    cout << app.isBalanced("((a+b)*c)") << endl;
    cout << app.isBalanced("((a+b)") << endl;
    
    cout << app.infixToPostfix("(a+b)*c") << endl;
    
    return 0;
}