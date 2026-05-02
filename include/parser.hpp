#pragma once

#include <vector>
#include <iostream>

#include "lexer.hpp"

static std::string builtin[] = {
    "defun",
    "let"
    // etc.
};

enum class NodeType{
    NONE,
    ROOT,
    LIST,
    SYMBOL,
    NUMBER,
    STRING,
    QUOTE
};

struct Node{
    NodeType type;

    std::string value;

    std::vector<Node> children;

};

inline std::string nodeTypeToString(NodeType type){
    switch (type){
        default: return "???";
        case NodeType::NONE: return "None";
        case NodeType::LIST: return "List";
        case NodeType::ROOT: return "Root";
        case NodeType::SYMBOL: return "Symbol";
        case NodeType::NUMBER: return "Number";
        case NodeType::STRING: return "String";
        case NodeType::QUOTE: return "Quote";
    }
}

inline void printSpaces(int spaces){for(int i=0;i<spaces;i++)printf(" ");}

inline void printNode(Node& node, int spaces=0){
    printSpaces(spaces);
    printf("Node of type: %s and value '%s' \n", nodeTypeToString(node.type).c_str(), node.value.c_str());
    
    
    for(int i=0;i<node.children.size();i++){
        printNode(node.children.at(i), spaces+4);
    }
    
}

class Parser{
public:
    Parser(const std::vector<Token>& t) : tokens(t) { }

    void parse();

    Node getRoot() { return root; }

private:
    std::vector<Token> tokens;
    size_t pos=0;
    

    Node root; // root

    Token current(){ 
        if (pos < tokens.size()){ 
            return tokens.at(pos); 
        } 
        std::cerr << "Unexpected end of token stream" << std::endl;     
        exit(1);
    }

    // get current then increase pos 
    Token advance(){
        if (pos < tokens.size()){ 
            return tokens.at(pos++); 
        } 
        std::cerr << "Unexpected end of token stream while advancing" << std::endl;     
        exit(1);
    }

    Token peek(int i=1){
        if(pos + i < tokens.size()){
            return tokens.at(pos + i);
        }
        std::cerr << "Unexpected end of token stream while peeking" << std::endl;     
        exit(1);
    }


    Node parseExpression();
    Node parseQuotedList();


    void printError(const std::string& msg);
};