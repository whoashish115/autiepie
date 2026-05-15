#include <iostream>
#include "regex.h"

int main() {
    std::cout << std::boolalpha;

    try {
        Regex a("abc");
        std::cout << "abc vs abc  -> " << a.match("abc") << std::endl;
        std::cout << "abc vs ab   -> " << a.match("ab") << std::endl;

        Regex b("a*");
        std::cout << "a* vs aaa   -> " << b.match("aaa") << std::endl;

        Regex c("cat|dog");
        std::cout << "cat|dog vs dog -> " << c.match("dog") << std::endl;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }

    return 0;
}
