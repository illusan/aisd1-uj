#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <string>
#include <vector>

int rpn(const std::vector<std::string>& input) {
    std::stack<int> S;
    for (auto& word : input) {
        if (word == "+" || word == "-" || word == "*" || word == "/") {
            int a = S.top();
            S.pop();
            int b = S.top();
            S.pop();
            if (word == "+") {
                S.push(b + a);
            } else if (word == "-") {
                S.push(b - a);
            } else if (word == "*") {
                S.push(b * a);
            } else {
                S.push(b / a);
            }
        } else {
            S.push(std::stoi(word));
        }
    }
    return S.top();
}

#endif
