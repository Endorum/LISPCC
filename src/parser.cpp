#include "../include/parser.hpp"



void Parser::parse() {
    
    
    root.type = NodeType::ROOT;
    root.value = "root";

    while(pos < tokens.size()){

        Node expr = parseExpression();
        
        root.children.push_back(expr);

        // pos++;
    }

    printNode(root);
}


Node Parser::parseExpression() {

    Token token = current();
    Node localTree;

    
    
    if(token.type == TokenType::LPAREN){
        
        

        localTree = {NodeType::LIST, "expression"};
        pos++; // past "("

        // fill with content
        while(pos < tokens.size()){
    
            if(current().type == TokenType::RPAREN){
                break;
            }

            localTree.children.push_back( parseExpression() );

        }

        if(current().type == TokenType::RPAREN){
            pos++;
        }

        return localTree;

    }


    else if(token.type == TokenType::NUMBER){
        localTree = {NodeType::NUMBER, token.value};
        pos++;
    }
    else if(token.type == TokenType::SYMBOL){
        if(token.value == "\'"){
            localTree = parseQuotedList();
        }else{
            localTree = {NodeType::SYMBOL, token.value};
            pos++;
        }
        
    }else if(token.type == TokenType::STRING){
        localTree = {NodeType::STRING, token.value};
        pos++;
    }
    else{
        printError("parser: unknown token type");
    }

    return localTree;
}


Node Parser::parseQuotedList() {
    /*
    (sort '(1 3 41 2 4))
    */

    pos++; // past single quote
    
    if(current().type != TokenType::LPAREN){
        std::cerr << "parser: expected opening parenthesies after single quote" << std::endl;
        exit(1);
    }

    Node node;
    node.type = NodeType::QUOTE;

    // pos++; // past opening LPAREN 
    // while(current().type != TokenType::RPAREN && parenCounter == 1){
        
    //     if(current().type == TokenType::LPAREN) parenCounter++;
    //     if(current().type == TokenType::RPAREN) parenCounter--;

    //     Node child = parseExpression();

    //     node.children.push_back(child);

    // }
    // pos++;
    node.children.push_back(parseExpression());

    return node;
}
void Parser::printError(const std::string &msg) {

    printf("ERROR in parser:\n");
    printf("\t'%s'\n",msg.c_str());
    printf("last token:\n");
    printToken(current());
    printf("AST so far:\n");
    printNode(root);
    
    exit(1);
}

