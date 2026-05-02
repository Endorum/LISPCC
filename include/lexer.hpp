#pragma once


#include <vector>
#include <string>
#include <iostream>



enum class TokenType{
    LPAREN,
    RPAREN,
    NUMBER, // includes ints and float (?), but maybe store in the token which one it is?
    STRING,
    SYMBOL,  // everything else bascially 

    TTEOF // end of file
};

enum class DataType{
    NONE,
    STRING,
    INT,
    FLOAT
};

struct Token{
    TokenType type;

    std::string value;

    double dvalue; // just for the floats
    int    ivalue; // just for the ints

    DataType datatype = DataType::NONE;
};

inline std::string tokenTypeToString(TokenType type){
    switch(type){
        default: return "Unknonw Token type";
        case TokenType::LPAREN: return "LPAREN";
        case TokenType::RPAREN: return "RPAREN";
        case TokenType::NUMBER: return "NUMBER";
        case TokenType::STRING: return "STRING";
        case TokenType::SYMBOL: return "SYMBOL";
    }
}

inline std::string dataTypeToString(DataType type){
    switch(type){
        default: return "Unknonw Datatype type";
        case DataType::NONE:     return "NONE";
        case DataType::STRING:   return "STRING";
        case DataType::INT:      return "INT";
        case DataType::FLOAT:    return "FLOAT";
    }
}

inline void printToken(Token token){
    printf("token of type: %s and value '%s'", tokenTypeToString(token.type).c_str(), token.value.c_str());
    if(token.datatype == DataType::NONE){
        printf("\n");
    }else{
        printf(" datatype: %s\n", dataTypeToString(token.datatype).c_str());
    }
}

class Lexer{

public:
    Lexer(std::string& i) : input(i) {}

    void tokenize();

    std::vector<Token> getTokens(){return tokens;}
    

private:
    std::string input;
    size_t pos=0;

    Token readNumber();
    Token readSymbol();
    Token readString();

    void skipComments();

    std::vector<Token> tokens;
};