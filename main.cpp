#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include "regex.h"

struct TestCase
{
    std::string pattern;
    std::string text;
    bool expected;
    std::string description;
};

int main()
{
    std::cout << "\n"
              << std::string(120, '=') << std::endl;
    std::cout << "AUTIEPIE REGEX ENGINE" << std::endl;
    std::cout << std::string(120, '=') << "\n"
              << std::endl;

    try
    {
        std::vector<TestCase> testcases = {
            {"a", "a", true, "single literal match"},
            {"a", "b", false, "single literal no-match"},
            {"ab", "ab", true, "2 character literal"},
            {"abc", "abc", true, "3 character literal"},
            {"ab", "ba", false, "ordered literal"},
            {"hello", "hello", true, "word literal"},
            {"hello", "hallo", false, "literal character mismatch"},
            {"a*", "", true, "kleene zero occurrences"},
            {"a*", "a", true, "kleene 1 occurrence"},
            {"a*", "aa", true, "kleene 2 occurrences"},
            {"a*", "aaa", true, "kleene many occurrences"},
            {"a*", "b", false, "kleene wrong char"},
            {"a*b", "b", true, "kleene then literal (zero)"},
            {"a*b", "ab", true, "kleene then literal (1)"},
            {"a*b", "aaab", true, "kleene then literal (many)"},
            {"a*b", "aaa", false, "kleene then literal no final char"},
            {"a*b*", "", true, "multi kleene (both zero)"},
            {"a*b*", "a", true, "multi kleene (first only)"},
            {"a*b*", "ab", true, "multi kleene (both)"},
            {"a*b*", "aabb", true, "multi kleene (repeated)"},

        };

        int passed = 0;
        int failed = 0;

        std::cout << "Running " << testcases.size() << " test cases...\n"
                  << std::endl;
        std::cout << std::left << std::setw(25) << "Pattern"
                  << std::setw(15) << "Text"
                  << std::setw(10) << "Expected"
                  << std::setw(10) << "Got"
                  << std::setw(8) << "Status"
                  << "Description" << std::endl;
        std::cout << std::string(120, '=') << std::endl;

        for (const auto &test : testcases)
        {
            try
            {
                Regex regex(test.pattern);
                bool result = regex.match(test.text);

                bool pass = result == test.expected;
                if (pass)
                    passed++;
                else
                    failed++;

                std::cout << std::left << std::setw(25) << test.pattern
                          << std::setw(25) << ("\"" + test.text + "\"")
                          << std::setw(10) << (test.expected ? "true" : "false")
                          << std::setw(10) << (result ? "true" : "false")
                          << std::setw(10) << (pass ? "PASS" : "FAIL")
                          << test.description << std::endl;
            }
            catch (const std::exception &e)
            {
                failed++;
                std::cout << std::left << std::setw(25) << test.pattern
                          << std::setw(25) << ("\"" + test.text + "\"")
                          << std::setw(10) << (test.expected ? "true" : "false")
                          << std::setw(10) << "ERROR"
                          << std::setw(10) << "FAIL"
                          << "Exception: " << e.what() << std::endl;
            }
        }

        std::cout << std::string(120, '=') << std::endl;
        std::cout << "\nTEST CASES SUMMARY\n"
                  << "Total: " << (passed + failed) << " | "
                  << "Passed: " << passed << " | "
                  << "Failed: " << failed << std::endl;

        if (failed == 0)
        {
            std::cout << "\nALL TESTS PASSED!\n"
                      << std::endl;
        }
        else
        {
            std::cout << "\nSOME TESTS FAILED\n"
                      << std::endl;
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Fatal error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
