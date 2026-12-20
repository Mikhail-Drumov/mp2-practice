#include <iostream>
#include <cctype>
#include <sstream>
#include "tokenizer.h"

namespace {
	int FindOperandAt(const std::string& source, int i) {
		int j = i + 1;
		while (j < source.size() && (isalnum(source[j]) || source[j] == '_'))
			j++;
		return j;
	}

	int FindConstantAt(const std::string& source, int i) {
		int j = i + 1;
		int cnt = 0;
		while (j < source.size() && (isdigit(source[j]) || source[j] == '.'))
			cnt += source[j++] == '.';
		if (cnt > 1)
			throw std::invalid_argument("Too many dots in a constant");
		return j;
	}
}

std::vector<std::unique_ptr<Token>> Tokenize(const std::string& source) {
	std::vector<std::unique_ptr<Token>> result;
	try {
		for (int i = 0; i < source.size(); i++) {
			if (isspace(source[i])) continue;
			std::unique_ptr<Token> tok;
			if (source[i] == '(' || source[i] == '[' || source[i] == '{')
				tok = std::make_unique<TokenLBrace>(source[i]);
			else if (source[i] == ')' || source[i] == ']' || source[i] == '}')
				tok = std::make_unique<TokenRBrace>(source[i]);
			else if (isalpha(source[i]) || source[i] == '_') {
				int j = FindOperandAt(source, i);
				std::string name = source.substr(i, j - i);
				tok = std::make_unique<TokenOperand>(name);
				i = j - 1;
			}
			else if (isdigit(source[i])) {
				int j = FindConstantAt(source, i);
				std::string str_value = source.substr(i, j - i);
				tok = std::make_unique<TokenConstant>(str_value);
				i = j - 1;
			}
			else
				tok = std::make_unique<TokenOperation>(source[i]);
			result.push_back(std::move(tok));
		}
		return result;
	}
	catch (std::exception& e) {
		std::cerr << "Exception when tokenizing string: " << source << std::endl;
		std::cerr << e.what() << std::endl;
		throw;
	}
}