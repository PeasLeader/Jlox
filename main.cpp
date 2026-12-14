#include <cstring>
#include <iostream>
#include <vector>
#include "Scanner.h"
#include "Token.h"
#include <fstream>
#include <string_view>

#include "AstPrinter.h"
#include "Error.h"
#include "Parser.h"

std::string readFile(std::string_view path)
{
    // std::ios::in opens the file for reading , std::ios::binary convert the file to binary... , std::ios::ate move
    // the pointer in the last
    std::ifstream file{path.data(), std::ios::in | std::ios::binary |
                                    std::ios::ate};
    if (!file) {
        std::cerr << "Failed to open file " << path << ": "
                  << std::strerror(errno) << "\n";
        std::exit(74);
    };

    std::string contents;
    // file.tellg() tell where the current pointer is
    contents.resize(file.tellg());

    // move the pointer to begining of file
    file.seekg(0, std::ios::beg);
    // read the file
    file.read(contents.data(), contents.size());

    return contents;
}


void run(std::string_view source)
{
    Scanner scanner {source};
    std::vector<Token> tokens = scanner.scanTokens();
    Parser parser {tokens};
    std::shared_ptr<Expr> expression = parser.parse();

    // For now, just print the tokens.
    if (hadError) return;

    std::cout << AstPrinter{}.print(expression) << std::endl;

}

void runFile(std::string_view path)
{
    std::string contents = readFile(path);
    run(contents);

    if (hadError)
    {
        std::exit(65);
    }

}




void runPrompt()
{
    for (;;)
    {
        std::cout << "> ";
        std::string line;
        if (!std::getline(std::cin,line))
            break;
        run(line);
        hadError = false;
    }
}







int main(int argc, char* argv[])
{
    if (argc > 2)
    {
        std::cout << "Usage: jlox [script]\n";
        std::exit(64);
    } else if (argc == 2)
    {
        runFile(argv[1]);
    } else
    {
        runPrompt();
    }
}