#include <iostream>
#include "lexer/lexer.h"
#include "parser/parser.h"

int main() {
    std::string pattern = "cat|dog";

    try {
        auto tokens = Lexer::tokenize(pattern);
        auto ast = Parser::parse(tokens);

        std::cout << "pattern: " << pattern << std::endl;
        std::cout << "root node: " << static_cast<int>(ast->node_type()) << std::endl;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
