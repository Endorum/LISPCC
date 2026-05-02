#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>



#include "../include/lexer.hpp"
#include "../include/parser.hpp"
#include "../include/ir.hpp"


std::string readFile(const std::string& filename) {
    std::ifstream inFile(filename);
    if (!inFile) {
        throw std::runtime_error("main.cpp: Failed to open input file: " + filename);
    }
    return std::string((std::istreambuf_iterator<char>(inFile)),
                        std::istreambuf_iterator<char>());
}


int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_file.lisp> <output_file.asm>\n";
        return 1;
    }

    std::string inputFile = argv[1];
    std::string outputFile = argv[2];

    std::string code = readFile(inputFile);

    Lexer lexer(code);

    lexer.tokenize();

    Parser parser( lexer.getTokens() );

    parser.parse();

    Generator generator(parser.getRoot());

    generator.generate();
    
    

    return 0;
}