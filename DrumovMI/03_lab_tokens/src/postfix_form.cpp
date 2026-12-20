#include "postfix_form.h"
#include "stack.h"

std::map<char, int> TArithmeticExpression::priority{
    { '+', 1 },{ '-', 1 },{ '*', 2 },{ '/', 2 }
};

double TArithmeticExpression::ComputeOperation(double op1, double op2, char operation) {
    double ans = 0.0;
    switch (operation) {
    case '+': ans = op1 + op2; break;
    case '-': ans = op1 - op2; break;
    case '*': ans = op1 * op2; break;
    case '/':
        if (op2 == 0.0)
            throw std::invalid_argument("Division by zero");
        ans = op1 / op2;
        break;
    default:
        throw std::invalid_argument("Unknown operation");
    }
    return ans;
}

bool TArithmeticExpression::IsValidBraceSequence(const std::vector<std::unique_ptr<Token>>& toks) {
    TDynamicStack<char> braces(MAX_STACK_SIZE);
    for (int i = 0; i < toks.size(); i++) {
        if (toks[i]->Type() == TokenType::LBrace) {
            auto lb = static_cast<TokenLBrace*>(toks[i].get());
            braces.Push(lb->Brace());
        }
        else if (toks[i]->Type() == TokenType::RBrace) {
            auto rb = static_cast<TokenRBrace*>(toks[i].get());

            if (braces.IsEmpty()) return false;

            char open = braces.Top();
            char close = rb->Brace();
            if (!(open == '(' && close == ')' ||
                open == '[' && close == ']' ||
                open == '{' && close == '}'))
                return false;
            braces.Pop();
        }
    }
    return braces.IsEmpty();
}

bool TArithmeticExpression::IsValidArithmeticExpression(
    const std::vector<std::unique_ptr<Token>>& toks) {
    if (!IsValidBraceSequence(toks))
        return false;

    if (toks.empty())
        return false;

    // start with operation (except unary minus)
    if (toks[0]->Type() == TokenType::Operation) {
        auto* op = static_cast<TokenOperation*>(toks[0].get());
        if (op->GetOperation() != '-')
            return false;
    }

    for (size_t i = 0; i + 1 < toks.size(); ++i) {
        TokenType cur = toks[i]->Type();
        TokenType nxt = toks[i + 1]->Type();

        if (cur == TokenType::Operation && nxt == TokenType::Operation)
            return false;

        if (cur == TokenType::LBrace && nxt == TokenType::RBrace)
            return false;

        if (cur == TokenType::LBrace && nxt == TokenType::Operation) {
            auto* op = static_cast<TokenOperation*>(toks[i + 1].get());
            if (op->GetOperation() == '*' || op->GetOperation() == '/')
                return false;
        }

        if ((cur == TokenType::Operand || cur == TokenType::Constant) &&
            (nxt == TokenType::Operand || nxt == TokenType::Constant))
            return false;
    }

    if (toks.back()->Type() == TokenType::Operation)
        return false;

    return true;
}

void TArithmeticExpression::ToPostfix() {
    TDynamicStack<std::unique_ptr<Token>> st(MAX_STACK_SIZE);
    TokenType prevType = TokenType::LBrace;  // "виртуальная скобка" до начала

    for (size_t i = 0; i < toks.size(); ++i) {
        std::unique_ptr<Token>& tok = toks[i];
        TokenType curType = tok->Type();

        switch (curType) {
        case TokenType::Operand: {
            auto* op = static_cast<TokenOperand*>(tok.get());
            operands.insert(op->GetName());
            postfix_toks.push_back(std::move(tok));
            break;
        }
        case TokenType::Constant:
            postfix_toks.push_back(std::move(tok));
            break;

        case TokenType::LBrace:
            st.Push(std::move(tok));
            break;

        case TokenType::RBrace:
            while (!st.IsEmpty()) {
                std::unique_ptr<Token> top = std::move(st.Top());
                st.Pop();
                if (top->Type() == TokenType::LBrace) break;
                postfix_toks.push_back(std::move(top));
            }
            break;

        case TokenType::Operation: {
            char op = static_cast<TokenOperation*>(tok.get())->GetOperation();

            // unary minus
            if (op == '-' && (i == 0 || prevType == TokenType::LBrace)) {
                postfix_toks.push_back(std::make_unique<TokenConstant>("0"));
                st.Push(std::move(tok));
                break;
            }

            while (!st.IsEmpty()) {
                auto& top = st.Top();
                if (top->Type() != TokenType::Operation) break;
                char topOp = static_cast<TokenOperation*>(top.get())->GetOperation();
                if (priority[topOp] < priority[op]) break;
                postfix_toks.push_back(std::move(top));
                st.Pop();
            }
            st.Push(std::move(tok));
            break;
        }
        }

        prevType = curType;
    }

    while (!st.IsEmpty()) {
        std::unique_ptr<Token> top = std::move(st.Top());
        st.Pop();
        postfix_toks.push_back(std::move(top));
    }
}

double TArithmeticExpression::Calculate(const std::map<std::string, double>& values) {
    TDynamicStack<double> st(MAX_STACK_SIZE);

    for (const auto& tok : postfix_toks) {
        switch (tok->Type()) {
        case TokenType::Constant: {
            st.Push(static_cast<TokenConstant*>(tok.get())->GetValue());
            break;
        }
        case TokenType::Operand: {
            const std::string& name = static_cast<TokenOperand*>(tok.get())->GetName();

            auto it = values.find(name);
            if (it == values.end())
                throw std::invalid_argument("No value for operand: " + name);
            st.Push(it->second);
            break;
        }
        case TokenType::Operation: {
            char op = static_cast<TokenOperation*>(tok.get())->GetOperation();

            if (st.IsEmpty())
                throw std::invalid_argument("Not enough operands");
            double right = st.Top(); st.Pop();
            if (st.IsEmpty())
                throw std::invalid_argument("Not enough operands");
            double left = st.Top(); st.Pop();

            st.Push(ComputeOperation(left, right, op));
            break;
        }
        default:
            throw std::invalid_argument("Unexpected token in postfix: " + tok->ToString());
        }
    }

    if (st.IsEmpty())
        return NAN;
    double result = st.Top(); st.Pop();
    return result;
}