#include "../include/ir.hpp"



bool isOperator(std::string v){
    return v == "+" ||
           v == "-" ||
           v == "*" ||
           v == "/" ||
           v == "<" ||
           v == ">" ||

           v == "==" ||
           v == ">=" ||
           v == "<=" || 0;

}

bool isKeyword(std::string v){
    return v == "defun" ||
           v == "let" ||
           v == "print" ||
           v == "if" || 0;
}

bool Generator::isFunction(const std::string& v){
    for(int i=0;i<functions.size();i++){
        Function* f = functions.at(i);
        
        if(f && f->name == v) return true;

    }

    return false;
}

Value Generator::generateCode(Node node) {

    current = node;


    if(node.type == NodeType::ROOT){

        for(int i=0;i<node.children.size();i++){
            Node child = node.children[i];

            Value child_val = generateCode(child);

        }

    }
    
    else if(node.type == NodeType::LIST){

        if(node.children.size() <= 0){
            printError("Empty list expression");
        }

        Node first = node.children.at(0);
        std::string firstValue = first.value;

        if(isOperator(firstValue)){
            return generateOperator(node);
        }            

        else if(isKeyword(firstValue)){
            return generateKeyword(node);
        }

        else if(isFunction(firstValue)){
            return generateFuncCall(node);
        }

    }

    else if(node.type == NodeType::NUMBER){
        return generateNumber(node);
    }

    else if(node.type == NodeType::SYMBOL){
        return generateSymbol(node);
    }

    else if(node.type == NodeType::STRING){
        return generateString(node);
    }

    return Value();
}

Value Generator::generateNumber(Node node){
    Value val(node.value, ValType::IMM_NUM);

    return val;
}

Value Generator::generateOperator(Node node){

    Node opNode = node.children.at(0);
    
    std::string op = opNode.value;

    // printf("generate Operator: %s\n", op.c_str());

    Value dst = generateTmp();

    if(node.children.size() != 3){
        printError("Operator assumes to have exactly two operands");
    }

    Value srcA = generateCode(node.children.at(1));
    Value srcB = generateCode(node.children.at(2));

    if(op == "+"){
        emit(InstrType::ADD, {dst, srcA, srcB});
    }else if(op == "-"){
        emit(InstrType::SUB, {dst, srcA, srcB});
    }else if(op == "*"){
        emit(InstrType::MUL, {dst, srcA, srcB});
    }else if(op == "/"){
        emit(InstrType::DIV, {dst, srcA, srcB});
    }else if(op == ">"){
        emit(InstrType::GREATER, {dst, srcA, srcB});
    }else if(op == "<"){
        emit(InstrType::LESS, {dst, srcA, srcB});
    }

    return dst;
}

Value Generator::generateSymbol(Node node){

    // printf("searching for %s\n",node.value.c_str());
    
    // find symbol, first in local function table
    Function* f = current_func;
    for(int i=0;i<f->symbols.size();i++){
        Value local = f->symbols.at(i);

        if(local.value == node.value){
            // printf("found local: \n%s\n", local.str().c_str());
            
            return local;
        }
    }
    
    // then try global
    for(int i=0;i<global_symbols.size();i++){
        Value global = global_symbols.at(i);

        if(global.value == node.value){
            // printf("found global: \n%s\n", global.str().c_str());

            return global;
        }
    }

    // coould not find symbol
    printError("Symbol: " + node.value + " Could not be resolved");
    return Value();
}

Value Generator::generateString(Node node){
    Value result = generateTmp();

    Value str;
    str.value = node.value;
    str.type = ValType::IMM_STRING;
    str.off = stringCount++;

    emit(InstrType::LOADSTR, {result, str});

    return result;
}

Value Generator::generateKeyword(Node node){

    

    std::string kw = node.children.at(0).value;

    // define function
    if(kw == "defun"){
        return generateDefun(node);
    }

    else if(kw == "let"){
        return generateLet(node);
    }

    else if(kw == "if"){
        return generateIf(node);
    }

    else if(kw == "print"){
        return generatePrint(node);
    }

    printError("Unknown keyword: " + node.value);

    return Value();
}

Value Generator::generateFuncCall(Node node){

    if(node.children.size() < 1){
        printError("Function call must contain at least the functions name");
    }

    Node nameNode = node.children.at(0);

    Function* func = nullptr;

    for(int i=0;i<functions.size();i++){
        Function* f = functions.at(i);

        if(f && f->name == nameNode.value){
            func = f;
        }
    }

    if(!func){
        printError("Could not resolve function name: " + nameNode.value);
    }

    size_t argCount = node.children.size() - 1;
    

    if (func->paramCount != argCount){
        printError("Wrong number of arguments, function needs: " + std::to_string(func->paramCount) + " provieded: " + std::to_string(argCount));
    }

    for(int i=0;i<argCount;i++){
        Node argNode = node.children.at(i + 1);
        Value argValue = generateCode(argNode);
        argValue.off = i;
        emit(InstrType::SETARG, {argValue});
    }


    emit(InstrType::CALL, 
        {Value(nameNode.value, ValType::NONE)}
    );

    Value returnValue;
    returnValue.off = 0;
    returnValue.type = ValType::RETURNVALUE;

    return returnValue;

}

Value Generator::generateDefun(Node node) {

    /*
    Syntax:
    (defun name ( < param list >)
        (...)
        (...)
        (...)
    )
    
    */

    if(node.children.size() < 4){
        printError("Function definition needs at least a name, a parameter list, a body");
    }

    Node name = node.children.at(1);
    Node params = node.children.at(2);

    


    // emitting the label
    emit(InstrType::LABEL, { Value(name.value, ValType::IMM_STRING) });

    localCount = 0;
    tempCount  = 0;

    Function* func = new Function;
    func->name = name.value;



    for(int i=0; i<params.children.size(); i++){
        Node param = params.children.at(i);

        Value param_value = generateParameter(param.value, i);  

        // add to funciton local table
        func->symbols.push_back(param_value);
    }

    

    
    Value retValue;
    
    current_func = func;

    // start body at idx 2
    for(int i=3; i < node.children.size(); i++){
        retValue = generateCode(node.children.at(i));
    }
    
    func->localCount = localCount;
    func->tempCount = tempCount;
    func->paramCount = params.children.size();

    Value retDest;
    retDest.off = 0;
    retDest.type = ValType::RETURNVALUE;

    emit(InstrType::RETURN, {retDest, retValue});

    printf("Got Function:\n");
    std::cout << current_func->str() << std::endl;

    functions.push_back(func);    

    current_func = nullptr;
    return retValue;
}

Value Generator::generateLet(Node node){
    /*
    syntax:
    (let name initvalue)
    */
    
    if(node.children.size() != 3){
        printError("let syntax (let name initvalue)");
    }

    Node name = node.children.at(1);
    Node initNode = node.children.at(2);

    if(current_func == nullptr){
        // global
        Value global = generateGlobal(name.value);

    }else{
        // local

        Value local = generateLocal(name.value, current_func);

        current_func->symbols.push_back(local);

    }

    Value initValue = generateCode(initNode);

    return {};

}

Value Generator::generateIf(Node node){
    /*
    syntax:
        (if <cond> 
            <true body>
            <false body>
        ) 

    important:
        evaluate order needs to be though about
    
    */

    

    if(node.children.size() != 4){
        printError("Invalid if syntax");
    }
    
    Node cond = node.children.at(1);

    Node trueExpr = node.children.at(2);
    Node falseExpr = node.children.at(3);

    Value condValue = generateCode(cond);
    Value trueValue = generateCode(trueExpr);
    Value falseValue = generateCode(falseExpr);

    Value result = generateTmp();

    emit(InstrType::IF, {result, condValue, trueValue, falseValue});


    return result;
}


Value Generator::generatePrint(Node node){

    if(node.children.size() != 2){
        printError("Invalid print syntax");
    }

    Value str = generateCode(node.children.at(1));

    emit(InstrType::PRINT, {str});

    return generateNil();
}

Value Generator::generateTmp() {
    Value temp;

    temp.value = "t" + std::to_string(tempCount);
    temp.type = ValType::TEMP;
    temp.off = tempCount;
    
    tempCount++;

    return temp;
}

Value Generator::generateLocal(const std::string& name, Function* scope){
    Value local;

    local.value = name;
    local.type = ValType::LOCAL;
    local.off = localCount;
    local.scope = scope;

    localCount++;

    return local;
}

Value Generator::generateGlobal(const std::string& name){
    Value global;

    global.type = ValType::GLOBAL;
    global.scope = nullptr;
    global.value = name;
    global.off = global_symbols.size();


    global_symbols.push_back(global);

    return global;
}


Value Generator::generateParameter(const std::string name, size_t index){
    Value param;

    param.value = name;
    param.type = ValType::PARAM;
    param.off = index;

    return param;
}

Value Generator::generateNil(){
    Value nil;

    nil.off = 0;
    nil.value = "0";
    nil.scope = nullptr;
    nil.type = ValType::NONE;

    return nil;
}

void Generator::printError(const std::string & msg) {

    
    printf("ERROR in IR Generator:\n");
    printf("\t'%s'\n",msg.c_str());
    printf("Last Node:\n");
    printNode(current);

    exit(1);
}



void Generator::emit(InstrType type, std::vector<Value> values) {
    // temporary
    std::cout << "(" << InstrTypeToString(type);

    for(int i=0;i<values.size();i++){
        std::cout << ", [" + values.at(i).str() + "]";
    }

    

    std::cout << ")" << std::endl;
}