#pragma once

#include <string>
#include "parser.hpp"

enum class ValType{
    NONE,
    PARAM,
    LOCAL,
    TEMP,
    GLOBAL,
    IMM_NUM,
    IMM_STRING,
    RETURNVALUE
};

inline std::string ValTypeToString(ValType type){
    switch(type){
        default: return "Unknown Value Type: " + std::to_string(static_cast<int>(type));
        case ValType::NONE: return "";
        case ValType::PARAM: return "PARAM";
        case ValType::LOCAL: return "LOCAL";
        case ValType::TEMP: return "TEMP";
        case ValType::GLOBAL: return "GLOBAL";
        case ValType::IMM_NUM: return "IMM_NUM";
        case ValType::IMM_STRING: return "IMM_STRING";
        case ValType::RETURNVALUE: return "RETURNVALUE";

        
    }
}

enum class InstrType{
    NONE,
    JUMP,
    ADD,
    SUB,
    MUL,
    DIV,
    GREATER,
    LESS,
    LABEL, // for functions
    RETURN,
    CALL,
    SETARG,
    IF,
    ASSIGN,
    LOADSTR,
    PRINT,
    // etc.
};  

inline std::string InstrTypeToString(InstrType type){
    switch(type){
        default: return "Unknown Instruction type";
        case InstrType::NONE: return "NONE";
        
        case InstrType::JUMP: return "JUMP";
        
        case InstrType::ADD: return "ADD";
        case InstrType::SUB: return "SUB";
        case InstrType::MUL: return "MUL";
        case InstrType::DIV: return "DIV";
        case InstrType::GREATER: return "GREATER";
        case InstrType::LESS: return "LESS";
        

        case InstrType::LABEL: return "LABEL";
        case InstrType::RETURN: return "RETURN";
        case InstrType::CALL: return "CALL";
        case InstrType::SETARG: return "SETARG";

        case InstrType::IF: return "IF";

        case InstrType::ASSIGN: return "ASSIGN";
        case InstrType::LOADSTR: return "LOADSTR";
        case InstrType::PRINT: return "PRINT";
        
          
        
    }
    
}

struct Function;

struct Value{
    std::string value;
    ValType type;

    size_t off=0;

    Function* scope = nullptr;

    Value(){


        // initilasing a global for returning values

    }

    Value(const std::string& n, ValType t = ValType::NONE) : value(n), type(t) {}

    std::string str(){
        return "value: " + value + " type: " + ValTypeToString(type) + " off: " + std::to_string(off); 
    }

};


struct Function{
    std::string name;
    std::vector<Value> symbols;
    size_t localCount = 0;
    size_t tempCount = 0;
    size_t paramCount = 0;

    std::string str(){
        std::string res;
        res = "Function: '" + name + "' "
            " localCount: " + std::to_string(localCount) +  
            " tempCount: " + std::to_string(tempCount) +  
            " paramCount: " + std::to_string(paramCount) +  " symbols: \n";
        for(int i=0;i<symbols.size();i++){
            res += "\t" + symbols.at(i).str() + "\n";
        }
        

        return res;
    }
};  


class Generator{

public:
    Generator(Node r) : root(r) {

        current_func = nullptr;
        

    }

    ~Generator(){

        if(current_func) delete current_func;

        for(int i=0;i<functions.size();i++) delete functions.at(i);
    }

    void generate(){
        generateCode(root);
    }

private:
    Node root;

    Node current;

    size_t tempCount = 0;
    size_t localCount = 0;
    size_t stringCount = 0;

    Function* current_func;

    std::vector<Value> global_symbols;

    std::vector<Function*> functions;

    bool isFunction(const std::string& v);

    Value generateCode(Node node);

    Value generateNumber(Node node);
    Value generateOperator(Node node);
    Value generateSymbol(Node node);
    Value generateString(Node node);
    
    
    Value generateFuncCall(Node node);
    Value generateDefun(Node node);
    Value generateLet(Node node);
    Value generateIf(Node node);
    Value generatePrint(Node node);

    Value generateKeyword(Node node);
    
    Value generateTmp();
    Value generateLocal(const std::string& name, Function* scope);
    Value generateGlobal(const std::string& name);
    Value generateParameter(const std::string name, size_t index);
    Value generateNil();

    void emit(InstrType type, std::vector<Value> values);

    void printError(const std::string& msg);

};



