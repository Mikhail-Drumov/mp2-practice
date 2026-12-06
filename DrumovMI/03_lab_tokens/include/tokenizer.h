#ifndef __Tokenizer_H__
#define __Tokenizer_H__

#include <string>
#include <vector>
#include <memory>
#include "token.h"

class Tokenizer {
	std::string source;
	std::vector<std::unique_ptr<Token>> result;

	static int FindOperandAt(const std::string&, int);
	static std::pair<double, int> FindConstantAt(const std::string&, int);
public:
	Tokenizer(std::string _source) : source(_source) {}
	std::string GetSource() const { return source; }
	void SetSource(const std::string& new_source) { source = new_source; }
	void Tokenize();
	const std::vector<std::unique_ptr<Token>>& GetTokens() const { return result; }
};

#endif