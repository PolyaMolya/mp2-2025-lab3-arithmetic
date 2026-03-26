#ifndef __ARITHMETIC_H__
#define __ARITHMETIC_H__

#include <string>
#include <vector>
#include "stack.h"

enum TokenType {
    NUMBER,
    VARIABLE,
    OPERATOR,
    BRACKET
};

struct Token {
    TokenType type;
    std::string value;
    size_t pos;

    Token(); 
    Token(TokenType t, const std::string& v, size_t p);
};

class TPostfix {
private:
    std::string infix;
    std::vector<Token> tokens;
    std::vector<Token> postfix;

    bool isOperator(char c) const;
    int priority(const std::string& op) const;
    bool isLeftAssociative(const std::string& op) const;

public:
    TPostfix(const std::string& expr);

    void tokenize();
    void validate();
    void toPostfix();
    double calculate();

    std::string getPostfixString() const;
};

#endif // __ARITHMETIC_H__