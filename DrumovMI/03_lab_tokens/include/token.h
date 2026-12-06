#ifndef __TToken_H__
#define __TToken_H__

#include <string>
#include <vector>
#include <map>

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

struct OperationInformation {
	int priority, arity;
	bool rightAssociative;
	double (*Apply)(double, double);

	OperationInformation(int _priority, int _arity, bool _rightAssociative,
		double (*_Apply)(double,double))
		: priority(_priority), arity(_arity), rightAssociative(_rightAssociative),
		Apply(_Apply) {
	}
};

class TokenOperation : public Token {
	static const std::map<std::string, OperationInformation> OperationTable;

	const std::string& operation;
public:
	explicit TokenOperation(const std::string& _operation)
		: operation(_operation) {}

	std::string ToString() const override { return operation; }
};

class TokenConstant : public Token {
	double value;
public:
	explicit TokenConstant(double _value) : value(_value) {}
	double GetValue() const { return value; }
	std::string ToString() const override { return std::to_string(value); }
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