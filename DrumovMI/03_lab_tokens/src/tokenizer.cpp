#include <cctype>
#include <sstream>
#include "tokenizer.h"

int Tokenizer::FindOperandAt(const std::string& source, int i) {
	int j = i + 1;
	while (j < source.size() && (isalpha(source[j]) || source[j] == '_'))
		j++;
	return j;
}

std::pair<double, int> Tokenizer::FindConstantAt(const std::string& source, int i) {
	std::stringstream ss;
	ss << source.substr(i);
	double num;
	if (!(ss >> num))
		throw std::exception("Something went wrong while trying to tokenize a constant");
	return std::make_pair<double, int>(val, ???);
}

void Tokenizer::Tokenize() {
	result.clear();
	for (int i = 0; i < source.size(); i++) {
		if (isspace(source[i])) continue;
		if (source[i] == '(' || source[i] == '[' || source[i] == '{') {
			std::unique_ptr<Token> tok = std::make_unique<TokenLBrace>(source[i]);
			result.push_back(tok);
		} else if (source[i] == '(' || source[i] == '[' || source[i] == '{') {
			std::unique_ptr<Token> tok = std::make_unique<TokenRBrace>(source[i]);
			result.push_back(tok);
		}
		else if (isalpha(source[i]) || source[i] == '_') {
			int j = FindOperandAt(source, i);
			std::string name = source.substr(i, j - i);
			std::unique_ptr<Token> tok = std::make_unique<TokenOperand>(name);
			result.push_back(tok);
		}
		else if (isdigit(source[i])) {
			std::stringstream ss;
			ss << source.substr(i);
			double num;
			if (!(ss >> num))
				throw std::exception("Something went wrong while trying to tokenize a constant");
			std::unique_ptr<Token> tok = std::make_unique<TokenOperand>(name);
			result.push_back(tok);
		}
	}
}