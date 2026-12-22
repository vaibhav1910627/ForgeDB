#include <iostream>
#include "tokenizer/tokenizer.h"

std::string tokenTypeName(TokenType type) {
    switch (type) {
        case TokenType::Keyword: return "KEYWORD";
        case TokenType::Identifier: return "IDENTIFIER";
        case TokenType::Number: return "NUMBER";
        case TokenType::String: return "STRING";
        case TokenType::Operator: return "OPERATOR";
        case TokenType::Punctuation: return "PUNCTUATION";
        case TokenType::EndOfInput: return "EOF";
    }
    return "UNKNOWN";
}

int main() {
    std::string query = 
     "SELECT name FROM users; -- comment";
    // "SELECT name FROM users; /* unfinished comment";
    // "SELECT name FROM users; --Fetch usernames\n"
    // "SELECT /* user information */ age FROM users;";
    // "SELECT users.name, price * 2 "
    // "FROM products WHERE price >= 100;";
try{
    Tokenizer tokenizer(query);
    std::vector<Token> tokens = tokenizer.tokenize();

    for (const Token& token: tokens) {
        std::cout << tokenTypeName(token.type)
            << " (" << token.lexeme << ") "
            << "[" << token.line << ":" << token.column << "]"
            << '\n';
    }
}
catch (const std::runtime_error& e) {
    std::cerr << "Tokenizer error: " << e.what() << '\n';
}
    return 0;
}