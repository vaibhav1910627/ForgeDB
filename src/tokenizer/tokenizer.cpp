//tokenizer.cpp defines how it actually works.
#include "tokenizer/tokenizer.h"
#include <cctype>
#include <algorithm>
#include <stdexcept>

Tokenizer::Tokenizer(const std::string& source)
    :source(source) /*the source in the left is the class member variable and the source in right is the constructor parameter think of it as this->source = source but in effecient way*/
    //it initializes the class member with the sql query passes to the constructor like Tokenizer tokenizer("Select name from users");
     {
}

bool Tokenizer::isAtEnd() const {
    return position >= source.length();
}

char Tokenizer::peek() const {
    if (isAtEnd()) {
        return '\0';
    }
    return source[position];
}

char Tokenizer::peekNext() const {
    if (position + 1 >= source.length()) {
        return '\0';
    }

    return source[position + 1];
}

char Tokenizer::advance() {
    char current = source[position++];

    if (current == '\n') {
        line++;
        column = 1;
    } else {
        column++;
    }

    return current;
}

void Tokenizer::skipWhitespace() {
    while (!isAtEnd() && std::isspace(static_cast<unsigned char>(peek()))) /*the char can sometimes be negative, so its a type safety for them*/ {
        advance();
    }
}

void Tokenizer::skipComment() {

    //for single line comment
    if (peek() == '-' && peekNext() == '-') {
        while(!isAtEnd() && peek() != '\n') {
            advance();
        }
    }

    else if (peek() == '/' && peekNext() == '*') {
        advance();
        advance();

        while (!isAtEnd()) {
            if (peek() == '*' && peekNext() == '/') {
                advance();
                advance();
                return;
            }

            advance();
        }

        throw std::runtime_error("Unterminated multi-line comment");
    }
}

bool Tokenizer::isAlpha(char c) const {
    return std::isalpha(static_cast<unsigned char>(c)) || c == '_';
}

bool Tokenizer::isDigit(char c) const {
    return std::isdigit(static_cast<unsigned char>(c));
}

bool Tokenizer::isPunctuation(char c) const {
    return c == ';' || c == ',' || c == '(' || c == ')' || c == '.';
}

std::string Tokenizer::scanIdentifier() {
    std::string s;

    while (!isAtEnd() && (isAlpha(peek()) || isDigit(peek()))) {
        s+=advance();
    }

    return s;
}

std::string Tokenizer::scanNumber() {
    std::string s;
    while(!isAtEnd() && isDigit(peek())) {
            s += advance();
        } 
        if(!isAtEnd() && peek() == '.' && isDigit(peekNext())) {
                s += advance();

                while(!isAtEnd() && isDigit(peek())) {
                    s += advance();
            }
        }

        return s;
}

std::string Tokenizer::scanOperator() {
    std::string op;
    char current = advance();

    op += current;

    if (!isAtEnd()) {
        char next = peek();

        if ((current == '>' && next == '=') || 
        (current == '<' && next == '=') || 
        (current == '!' && next == '=') ||
        (current == '<' && next == '>')) {
            op += advance();
        }
    }

    return op;

}


std::string Tokenizer::scanString() {
    std::string s;
    
    advance();

    while(!isAtEnd() && peek() != '\'') {
            if (peek() == '\n') {
                throw std::runtime_error("Newline inside string literal");
            }

            s+=advance();
        }
        if (isAtEnd()) {
            throw std::runtime_error("Unterminated string literal");
        }
        advance();

    return s;
}

TokenType Tokenizer::identifyKeyword(const std::string& text) const {
    std::string upper = text;

    std::transform(upper.begin(), upper.end(), upper.begin(), 
[](unsigned char c) {
    return static_cast<char>(std::toupper(c));
});

if (upper == "SELECT" || upper == "FROM" || upper == "WHERE" || upper == "INSERT" || upper == "INTO" || upper == "VALUES" || upper == "UPDATE" || upper == "SET" || upper == "DELETE" || upper == "CREATE" || upper == "TABLE") 
{
            return TokenType::Keyword;
        }

        return TokenType::Identifier;
}

std::vector<Token> Tokenizer::tokenize() {
    std::vector<Token> tokens;

    while(!isAtEnd()) {
        skipWhitespace();
        
        if (isAtEnd()) {
        break;
    }

    if ((peek() == '-' && peekNext() == '-') || (peek() == '/' && peekNext() == '*')) {
        skipComment();
        continue;
    }

    int startLine = line;
    int startColumn = column;

    char c = peek();

    if (isAlpha(c)) {
        std::string word = scanIdentifier();
        TokenType type = identifyKeyword(word);

        tokens.push_back({type, word, startLine, startColumn});
    }
    else if (isDigit(c)) {
        std::string number = scanNumber();

        tokens.push_back({
            TokenType::Number, number, startLine, startColumn
        });
    }
    else if (c == '\'') {
        std::string value = scanString();

        tokens.push_back({
            TokenType::String, value, startLine, startColumn
        });
    }
    else if (c == '=' || c == '>' || c == '<' || c == '!' ||
         c == '+' || c == '-' || c == '*' ||
         c == '/' || c == '%') {
        std::string op = scanOperator();

        if (op == "!") {
            throw std::runtime_error("Invalid operator: !");
        }

        tokens.push_back({
            TokenType::Operator, op, startLine, startColumn
        });

    } 
    else if (isPunctuation(c)) {
        std::string punctuation(1, advance());

        tokens.push_back({
            TokenType::Punctuation, punctuation, startLine, startColumn
        });
    }
    else {
        throw std::runtime_error(
            std::string("Unexpected character: ") + c
        );
    }
}

tokens.push_back({
    TokenType::EndOfInput, "", line, column
});

return tokens;
}