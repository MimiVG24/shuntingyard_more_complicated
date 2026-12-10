#include <stack>
#include <string>
#include <iostream>

// should parse expr like ((1.3+2.00)-5*sum((30*1),(2+1))+--7*avg(2,4))%11
// doesnt do much validation

double opCalc(const char& op, double a, double b) {
    if (op == '+') return a + b;
    else if (op == '*') return a*b;
    else if (op == '-') return b-a;
    else if (op == '/' && a != 0) return b/a;
    else if (op == '%') return (int)b%(int)a;
    else throw std::runtime_error("invalid op");
}

bool isOperation(char ch) {
    return (ch == '+' || ch == '-' || ch == '/' || ch == '*' || ch == '%');
}

int opPriority(const char& ch) {
    if (ch == '+' || ch == '-') return 1;
    else if (ch == '*' || ch == '/' || ch == '%') return 2;
    else return 0;
}

double applyFunc(const std::string& func, double arg1, double arg2) {
    if(func == "sum") return arg1 + arg2;
    if(func == "avg") return (arg1+arg2)/2;
    else throw std::runtime_error("invalid func");
}

double calculate(const std::string& expr) {
    std::stack<double> numStack;
    std::stack<char> opStack;
    std::stack<char> unaryStack;
    std::stack<std::string> funcsStack;
    bool hasDot = false;
    bool wasBracket = 0;
    int negativeCount = 0;
    std::string num;

    for(size_t i = 0; i < expr.size(); ++i) {
        char c = expr[i];
        if(c >= '0' && c <= '9') {
            num.push_back(c);
        }
        else if (c == '.') {
            if(hasDot) throw std::runtime_error("invalid double");
            hasDot = true;
            num.push_back(c);
        }
        else if(isOperation(c)) {
            if(num.empty() && !wasBracket) {
                unaryStack.push(c);
                continue;
            }
            if(!unaryStack.empty()) {
                while(!unaryStack.empty()) {
                    ++negativeCount;
                    unaryStack.pop();
                }
            }
            if(!num.empty()) {
                if (negativeCount % 2 != 0) {
                    numStack.push(std::stod(num)*(-1));
                    negativeCount = 0;
                }
                else {
                    numStack.push(std::stod(num));
                    negativeCount = 0;
                }
                num.clear();
                hasDot = false;
            }
            if(opStack.empty()) {
                opStack.push(c);
                wasBracket = 0;
                continue;
            }
            else if (opPriority(c) <= opPriority(opStack.top())) {
                while(!opStack.empty() && opStack.top() != '(') {
                    double temp1 = numStack.top();
                    numStack.pop();
                    double temp2 = numStack.top();
                    numStack.pop();
                    double calculated = opCalc(opStack.top(), temp1, temp2);
                    numStack.push(calculated);
                    opStack.pop();
                }
                wasBracket = 0;
            }
            opStack.push(c);
        }
        else if (c == ')') {
                if(!num.empty()) {
                    if(!unaryStack.empty()) {
                        while(!unaryStack.empty()) {
                            ++negativeCount;
                            unaryStack.pop();
                        }
                    }
                    if (negativeCount % 2 != 0) {
                        numStack.push(std::stod(num)*(-1));
                        negativeCount = 0;
                    }
                    else {
                        numStack.push(std::stod(num));
                        negativeCount = 0;
                        // handles empty unary stack as well
                    }
                    num.clear();
                    hasDot = false;
                }
                if(opStack.top() == ',') {
                    double temp1 = numStack.top();
                    numStack.pop();
                    double temp2 = numStack.top();
                    numStack.pop();
                    double calculated = applyFunc(funcsStack.top(), temp1, temp2);
                    numStack.push(calculated);
                    opStack.pop(); // pops ,
                    //opStack.pop(); // pops (
                    funcsStack.pop();
                }
                while(opStack.top() != '(') {
                    double temp1 = numStack.top();
                    numStack.pop();
                    double temp2 = numStack.top();
                    numStack.pop();
                    double calculated = opCalc(opStack.top(), temp1, temp2);
                    numStack.push(calculated);
                    opStack.pop();
                }
                wasBracket = 1;
                opStack.pop(); 
        }
        else if (c == '(') opStack.push(c);
        else if(c == ',') {
            if(!num.empty()) {
                if(!unaryStack.empty()) {
                    while(!unaryStack.empty()) {
                        ++negativeCount;
                        unaryStack.pop();
                    }
                }
                if (negativeCount % 2 != 0) {
                    numStack.push(std::stod(num)*(-1));
                    negativeCount = 0;
                }
                else {
                    numStack.push(std::stod(num));
                    negativeCount = 0;
                    // handles empty unary stack as well
                }
                num.clear();
                hasDot = false;
            }
            opStack.push(c);
        }
        else if (c == 's') {
            funcsStack.push("sum");
            i+=2; // skip 'um'
        }
        else if (c == 'a') {
            funcsStack.push("avg");
            i+=2; // skip 'vg'
        }
        else throw std::runtime_error("invalid expression");
    }

    if(!num.empty()) {
        if(!unaryStack.empty()) {
            while(!unaryStack.empty()) {
                ++negativeCount;
                unaryStack.pop();
            }
        }
        if (negativeCount % 2 != 0) {
            numStack.push(std::stod(num)*(-1));
            negativeCount = 0;
        }
        else {
            numStack.push(std::stod(num));
            negativeCount = 0;
            // handles empty unary stack as well
        }
        num.clear();
        hasDot = false;
    }

    while(!opStack.empty()) {
        double temp1 = numStack.top();
        numStack.pop();
        double temp2 = numStack.top();
        numStack.pop();
        double calculated = opCalc(opStack.top(), temp1, temp2);
        numStack.push(calculated);
        opStack.pop();
    }

    if(!opStack.empty()) throw std::runtime_error("stack is not empty in the end");

    return numStack.top();
}

int main() {

    std::string expr;
    std::cin >> expr;

    std::cout << calculate(expr);

    return 0;
}
