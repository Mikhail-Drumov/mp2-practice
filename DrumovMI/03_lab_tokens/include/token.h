#ifndef __TToken_H__
#define __TToken_H__

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <cstdlib>

enum TokenType {
	Operand, Operation, Constant, LBrace, RBrace
};

class Token {
public:
	virtual ~Token() = default;
	virtual std::string ToString() const = 0;
	virtual TokenType Type() const = 0;
};

class TokenOperand : public Token {
	std::string name;
public:
	explicit TokenOperand(const std::string& _name) : name(_name) {}
	const std::string& GetName() const { return name; }
	std::string ToString() const override { return name; }
	TokenType Type() const override { return TokenType::Operand; }
};

class TokenOperation : public Token {
	static std::vector<char> operations;

	char operation;
public:
	explicit TokenOperation(char _operation)
		: operation(_operation) {
		if (std::find(operations.begin(), operations.end(), _operation) == operations.end())
			throw std::invalid_argument("Unknown operation");
	}

	char GetOperation() const { return operation; }
	std::string ToString() const override { return std::string(1, operation); }
	TokenType Type() const override { return TokenType::Operation; }
};

class TokenConstant : public Token {
	std::string str_value;
	double value;
public:
	explicit TokenConstant(const std::string& _str_value)
		: str_value(_str_value), value(strtod(_str_value.c_str(), NULL)) {}
	double GetValue() const { return value; }
	std::string ToString() const override { return str_value; }
	TokenType Type() const override { return TokenType::Constant; }
};

class TokenLBrace : public Token {
	char brace;
public:
	TokenLBrace(char _brace) : brace(_brace) {}
	std::string ToString() const override { return std::string(1, brace); }
	char Brace() const { return brace; }
	TokenType Type() const override { return TokenType::LBrace; }
};

class TokenRBrace : public Token {
	char brace;
public:
	TokenRBrace(char _brace) : brace(_brace) {}
	std::string ToString() const override { return std::string(1, brace); }
	char Brace() const { return brace; }
	TokenType Type() const override { return TokenType::RBrace; }
};

#endif