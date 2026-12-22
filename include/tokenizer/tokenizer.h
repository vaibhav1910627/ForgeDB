//tokenizer.h declares what the tokenizer looks like 
#pragma once //once actually includes the file only once during compilation(interesting handling fr)

#include <string>
#include <vector>

enum class TokenType {
    Keyword,
    Identifier,
    Number,
    String,
    Operator,
    Punctuation,
    EndOfInput
};

struct Token {
    TokenType type;
    std::string lexeme; //lexeme in english is the root word/entity that holds all its forms and meanings, in programming it is the actual string representation of the token 
    int line;
    int column;
};

class Tokenizer {
    public:
        explicit Tokenizer(const std::string& source);
        //explicit states that whenever i make a function with tokenize as input that tokenize a string , it should always call tokenizer as like tokenize(str or source), so that the source is integrated with an identity of where it is (line column) and it has a type tokenizer ITS BASICALLY A SOUL WITH NO IDENTITY AS A STRING...

        std::vector<Token> tokenize();

    private:
        std::string source;
        std::size_t position = 0;
        int line = 1;
        int column = 1;

        bool isAtEnd() const;
        char peek() const; //this looks at the current character(the character in the right of cursor) without moving forward
        char advance(); //this looks at the current character moving one step further...
        char peekNext() const;

        void skipWhitespace();

        bool isAlpha(char c) const;
        bool isDigit(char c) const;
        bool isPunctuation(char c) const;
        

        std::string scanIdentifier();
        std::string scanNumber();
        std::string scanString();
        std::string scanOperator();

        void skipComment();


        TokenType identifyKeyword(const std::string& text) const;
};