#include <iostream>
#include "lexer/lexer.h"

int main() {
    std::string pattern = "(ab)*c|d";

    auto tokens = Lexer::tokenize(pattern);

    std::cout << "pattern: " << pattern << std::endl;
    for (const auto& t : tokens) {
        std::cout << t.to_string() << std::endl;
    }

    return 0;
}
