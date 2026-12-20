#ifndef __Tokenizer_H__
#define __Tokenizer_H__

#include <string>
#include <vector>
#include <memory>
#include "token.h"

std::vector<std::unique_ptr<Token>> Tokenize(const std::string&);

#endif