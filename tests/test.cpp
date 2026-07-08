#include <iostream>
#include "../include/regex.h"

int main() {
    std::cout << std::boolalpha;

    Regex animal("cat|dog|bird");
    std::cout << "animal.match(\"dog\") = "
              << animal.match("dog")
              << "    expected: true\n";

    Regex digits("[0-9]+");
    std::cout << "digits.match(\"2026\") = "
              << digits.match("2026")
              << "    expected: true\n";

    return 0;
}
