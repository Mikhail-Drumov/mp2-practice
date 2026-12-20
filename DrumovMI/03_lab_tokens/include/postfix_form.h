#ifndef __TArithmeticExpression_H__
#define __TArithmeticExpression_H__

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <cctype>
#include <cmath>
#include <memory>
#include "token.h"
#include "tokenizer.h"

const size_t MAX_STACK_SIZE = 1024;

class TArithmeticExpression {
    std::string infix;
    std::set<std::string> operands;
    std::vector<std::unique_ptr<Token>> toks, postfix_toks;
    static std::map<char, int> priority;

    static bool IsValidBraceSequence(const std::vector<std::unique_ptr<Token>>& toks);
    static bool IsValidArithmeticExpression(const std::vector<std::unique_ptr<Token>>& toks);
    static double ComputeOperation(double op1, double op2, char operation);

    void ToPostfix();
public:

    TArithmeticExpression(const std::string& s) : infix(s), toks(Tokenize(s)) {
        if (!IsValidArithmeticExpression(toks))
            throw std::invalid_argument("Invalid arithmetic expression");
        ToPostfix();
    }

    std::string GetInfix() const { return infix; }

    std::string GetPostfix() const {
        std::string out;
        for (const auto& t : postfix_toks) {
            if (t) { out += t->ToString(); out += ' '; }
        }
        if (out.back() == ' ') out.pop_back();
        return out;
    }

    std::set<std::string> GetOperands() const { return operands; }

    double Calculate(const std::map<std::string, double>& values);
};

#endif