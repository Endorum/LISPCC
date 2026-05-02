

#include "../include/lexer.hpp"


void Lexer::tokenize() {

    char c;
    Token token;

    while(pos < input.length()){
        c = input.at(pos);

        if(c == EOF) break;
        
        if(isspace(c)){
            pos++;
        }
        else if(c == '('){
            pos++;
            tokens.push_back({TokenType::LPAREN, "("});
        }
        else if(c == ')'){
            pos++;
            tokens.push_back({TokenType::RPAREN, ")"});
        }
        else if(isdigit(c) || (c == '-' && (pos+1 < input.length()) && isdigit(input.at(pos + 1)))){
            tokens.push_back(readNumber());
        }
        else if(c == '\"'){
            tokens.push_back(readString());
        }
        else if(c == ';' && pos+1 < input.length() && input.at(pos+1) == ';'){
            skipComments();
        }
        else if(!isspace(c)){
            tokens.push_back(readSymbol());
        }
    
        else{
            // fall back
            pos++;
        }
        
    }

    
    // for(int i=0;i<tokens.size();i++){
    //     printToken(tokens[i]);
    // }
}

Token Lexer::readNumber() {

    size_t start = pos;
    bool hasDot = false;
    bool hasMinus = false;
    
    while (pos < input.size() &&
            (isdigit(input.at(pos)) || input.at(pos) == '.' || input.at(pos) == '-') ){

        if (input.at(pos) == '.') {
            if (hasDot) {
                std::cerr << "Can only contain one dot!" << std::endl;
                exit(1);
            }
            hasDot = true;
        }

        if (input.at(pos) == '-') {
            if (hasMinus) {
                std::cerr << "Can only contain one minus" << std::endl;
                exit(1);
            }
            if(pos > start){
                std::cerr << "Minus has to be at the start" << std::endl;
                exit(1);
            }
            hasMinus = true;
        }

        pos++;
    }

    std::string num_str = input.substr(start, pos - start);
    
    Token token;
    token.type = TokenType::NUMBER;
    token.value = num_str;

    if(hasDot){
        token.datatype = DataType::FLOAT;    
        token.dvalue = std::strtod(num_str.c_str(), NULL);
    }else{
        token.datatype = DataType::INT;
        token.ivalue = (int)(std::strtod(num_str.c_str(), NULL));
    }

    return token;
}



Token Lexer::readSymbol(){
    size_t start = pos;

    while(pos < input.length()){

        char c = input.at(pos);

        // if c is one of the delims break
        if(
            c == ' ' ||
            c == ')' ||
            c == '(' ||
            c == '\n' ||
            c == '\t' || 0
        ) break;

        pos++;
    }

    std::string value = input.substr(start, pos - start);

    return {TokenType::SYMBOL, value};
}


Token Lexer::readString() {

    size_t start = pos;

    pos++; // past the beginning "
    
    while(pos < input.length()){
        char c = input.at(pos);

        if(c == '\"' && pos-1 > 0 && input.at(pos-1) != '\\' ){
            break;
        }

        pos++;
    }

    std::string value = input.substr(start+1, pos - (start+1));

    printf("Found string literal: \'%s\' ", value.c_str());

    Token token;
    token.type = TokenType::STRING;
    token.value = value;
    token.datatype = DataType::STRING;

    pos++;

    return token;
}

void Lexer::skipComments() {
    
    while(pos < input.length()){

        if(input.at(pos) == '\n') break;

        pos++;  
    }
    pos++; // skip nl

}