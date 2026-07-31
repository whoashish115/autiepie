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

            {"a|b", "a", true, "alternation first branch"},
            {"a|b", "b", true, "alternation second branch"},
            {"a|b", "c", false, "alternation no match"},
            {"cat|dog", "cat", true, "alternation word first"},
            {"cat|dog", "dog", true, "alternation word second"},
            {"cat|dog", "bird", false, "alternation word no match"},
            {"a|b|c", "a", true, "3-way alternation first"},
            {"a|b|c", "b", true, "3-way alternation second"},
            {"a|b|c", "c", true, "3-way alternation third"},
            {"a|b|c", "d", false, "3-way alternation no match"},
            {"cat|ca", "ca", true, "alternation shorter match"},
            {"ca|cat", "cat", true, "alternation longer match"},
            {"(a)", "a", true, "group single char"},
            {"(ab)", "ab", true, "group literal"},
            {"(a|b)", "a", true, "group alternation first"},
            {"(a|b)", "b", true, "group alternation second"},
            {"(ab)*", "", true, "group kleene zero"},
            {"(ab)*", "ab", true, "group kleene 1"},
            {"(ab)*", "abab", true, "group kleene multiple"},
            {"(ab)*", "aba", false, "group kleene incomplete"},
            {"(a|b)*", "abab", true, "group alternation kleene multiple"},
            {"(a|b)*c", "abac", true, "group alternation multiple then literal"},
            {"()", "", true, "empty group matches empty"},
            {"()a", "a", true, "empty group then literal"},
            {"a()", "a", true, "literal then empty group"},

            {"a+", "a", true, "plus: 1 occurrence"},
            {"a+", "aa", true, "plus: 2 occurrences"},
            {"a+", "aaa", true, "plus: many occurrences"},
            {"a+", "", false, "plus: zero occurrences (fails)"},
            {"a+", "b", false, "plus: wrong char"},
            {"a+b", "ab", true, "plus then literal (1)"},
            {"a+b", "aaab", true, "plus then literal (many)"},
            {"a+b", "b", false, "plus then literal (zero fails)"},
            {"a+b+", "ab", true, "multi plus"},
            {"a+b+", "aabb", true, "multi plus repeated"},
            {"a+b+", "a", false, "multi plus missing second"},
            {"(a|b)+", "a", true, "group alternation plus single"},
            {"(a|b)+", "", false, "group alternation plus zero (fails)"},

            {"a?", "", true, "question: zero occurrences"},
            {"a?", "a", true, "question: 1 occurrence"},
            {"a?", "aa", false, "question: 2 occurrences (fails)"},
            {"a?b", "b", true, "question then literal (zero)"},
            {"a?b", "ab", true, "question then literal (1)"},
            {"a?b", "aab", false, "question then literal (2 fails)"},
            {"colou?r", "color", true, "optional u in color"},
            {"colou?r", "colour", true, "optional u in colour"},
            {"colou?r", "colur", false, "Missing l"},
            {"(a|b)?", "", true, "group alternation question zero"},
            {"(a|b)?", "a", true, "group alternation question 1"},
            {"(a|b)?", "ab", false, "group alternation question 2 (fails)"},

            {".", "a", true, "wildcard matches letter"},
            {".", "5", true, "wildcard matches digit"},
            {".", " ", true, "wildcard matches space"},
            {"..", "ab", true, "2 wildcard"},
            {"..", "a", false, "2 wildcard needs 2 chars"},
            {"a.c", "abc", true, "wildcard between literals"},
            {"a.c", "adc", true, "wildcard any char"},
            {"a.c", "ac", false, "wildcard needs 1 char"},
            {"a.*b", "axxxb", true, "wildcard with kleene"},

            {"[a]", "a", true, "character single match"},
            {"[a]", "b", false, "character single no-match"},
            {"[abc]", "a", true, "character multi first"},
            {"[abc]", "b", true, "character multi middle"},
            {"[abc]", "c", true, "character multi last"},
            {"[abc]", "d", false, "character multi no-match"},

            {"[a-z]", "a", true, "character range lowercase first"},
            {"[a-z]", "m", true, "character range lowercase middle"},
            {"[a-z]", "z", true, "character range lowercase last"},
            {"[a-z]", "A", false, "character range case sensitive"},
            {"[A-Z]", "A", true, "character range uppercase"},
            {"[0-9]", "5", true, "character range digit"},
            {"[0-9]", "a", false, "character range digit no-match"},
            {"[a-zA-Z0-9]", "a", true, "both ranges lowercase"},
            {"[a-zA-Z0-9]", "Z", true, "both ranges uppercase"},
            {"[a-zA-Z0-9]", "5", true, "both ranges digit"},
            {"[a-zA-Z0-9]+", "abc123XYZ", true, "range with plus"},
            {"[a-z]+", "hello", true, "character range with plus"},
            {"[a-z]+", "123", false, "character range with plus no-match"},
            {"[a-z][0-9]", "a5", true, "2 classes concatenated"},
            {"[a-z][0-9]", "5a", false, "2 classes wrong order"},

            {"[^a]", "b", true, "negated class match"},
            {"[^a]", "a", false, "negated class no-match"},
            {"[^0-9]", "a", true, "negated range non-digit"},
            {"[^0-9]", "5", false, "negated range digit no-match"},
            {"[^a-z]", "A", true, "negated lowercase match"},
            {"[^a-z]", "a", false, "negated lowercase no-match"},
            {"[^0-9][0-9]", "a5", true, "Negated then normal"},

            {"[-a]", "-", true, "hyphen at start of class"},
            {"[a-]", "-", true, "hyphen at end of class"},
            {"[a-z-]", "-", true, "hyphen after range"},
            {"[--0]", "-", true, "hyphen range"},

            {"^a", "a", true, "anchor start single match"},
            {"^a", "ba", false, "anchor start no-match if not first"},
            {"^hello", "hello", true, "anchor start word"},
            {"^hello", "say hello", false, "anchor start word not at beginning"},
            {"a$", "a", true, "anchor end single match"},
            {"a$", "ab", false, "anchor end no-match if not last"},
            {"world$", "world", true, "anchor end word"},
            {"world$", "world peace", false, "anchor end word not at ending"},
            {"^a$", "a", true, "both anchors single char"},
            {"^a$", "ab", false, "both anchors start ok but not end"},
            {"^a$", "ba", false, "both anchors end ok but not start"},
            {"^$", "", true, "empty string with both anchors"},
            {"^hello$", "hello", true, "both anchors complete match"},
            {"^.$", "x", true, "wildcard between anchors"},
            {"^.$", "ab", false, "wildcard between anchors length >1"},
            {"^[a-z]+$", "hello", true, "anchored char class"},
            {"^[a-z]+$", "hello123", false, "anchored char class rejects digits"},

            {"`*", "*", true, "escape asterisk"},
            {"`*", "aaa", false, "escape asterisk no-match"},
            {"`|", "|", true, "escape pipe"},
            {"`.b", ".b", true, "escape dot"},
            {"`(", "(", true, "escape paren"},
            {"`[a`]", "[a]", true, "escape bracket chars"},
            {"``", "`", true, "escape backtick"},
            {"`*`*", "**", true, "2 escape asterisks"},

            {"a\\b", "a\\b", true, "backslash is a plain literal here"},

            {"a*b*", "aaabbb", true, "multiple quantifiers both present"},
            {"(a*b)*", "ababab", true, "group with combined pattern"},
            {"[a-z]*[0-9]*", "", true, "optional combinations"},
            {"[a-z]*[0-9]*", "abc123", true, "letters then numbers"},
            {"(cat|dog)|bird", "cat", true, "nested alternation first"},
            {"(cat|dog)|bird", "bird", true, "nested alternation second"},
            {"(a*)*", "", true, "nested kleene zero"},
            {"(a*)*", "aaa", true, "nested kleene multiple"},
            {"(a+)+", "aaa", true, "nested plus"},
            {"(a?)?", "", true, "nested question zero"},
            {"(a?)?", "a", true, "nested question 1"},
            {"(a|b)+c", "aac", true, "alternation group plus then literal"},
            {"(a|b)+c", "bc", true, "alternation group plus then literal (single)"},
            {"(a|b)+c", "c", false, "alternation group plus then literal missing"},
            {"(ab|cd)*", "abcdab", true, "alternation inside kleene"},
            {"((a))", "a", true, "double nested group"},
            {"((a|b)|c)", "b", true, "nested alternation"},
            {"(ab|cd)+(ef|gh)*", "abcdefgh", true, "alternation groups both present"},
            {"(ab|cd)+(ef|gh)*", "cdab", true, "only first group repeated"},
            {"(ab|cd)+(ef|gh)*", "efgh", false, "only second group"},
            {"", "", true, "empty pattern empty string"},
            {"a", "", false, "non-empty pattern empty string"},
            {"", "a", false, "empty pattern non-empty string"},

            {"a{0}", "a", false, "Invalid brace syntax (not supported)"},
            {"(a|)", "", true, "empty branch matches empty"},
            {"(a|)", "a", true, "empty branch still matches the branch"},
            {"(x)?y", "y", true, "optional group skipped"},
            {"(x)?y", "xy", true, "optional group taken"},
            {"a?a?a?", "aa", true, "overlapping optionals"},
            {"(a|ab)(c|bcd)", "abcd", true, "branch choice depends on the rest"},
            {".*", "anything!", true, "dot star swallows everything"},
            {"[^ ]+", "no_spaces", true, "negated space class"},
            {"((a|b)*c)*", "abcc", true, "group nested two deep with quantifiers"},
            {"[0-9][0-9][0-9]", "123", true, "three digit classes in a row"},

            {"[a-z]x", "x", false, "class cannot be skipped"},
            {"[^a]b", "b", false, "negated class cannot be skipped"},
            {"a[0-9]b", "ab", false, "class in the middle still consumes"},
            {"[a-z]+", "", false, "class with plus needs at least one char"},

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

        std::cout << "\n"
                  << std::string(120, '=') << std::endl;
        std::cout << "SEARCH TESTS" << std::endl;
        std::cout << std::string(120, '=') << std::endl;
        std::vector<TestCase> search_tests = {
            {"ab", "xyzabdef", true, "find pattern at middle"},
            {"ab", "abxyz", true, "find pattern at start"},
            {"ab", "xyzab", true, "find pattern at end"},
            {"ab", "xyz", false, "pattern not found"},
            {"[0-9]", "abc123def", true, "find digit in string"},
            {"[a-z]+", "THE quick BROWN", true, "find lowercase word"},
            {"^abc", "abc123", true, "anchor at substring start works for search"},
            {"[0-9]$", "abc123", true, "anchor at substring end works for search"},
        };

        for (const auto &test : search_tests)
        {
            try
            {
                Regex regex(test.pattern);
                bool result = regex.search(test.text);

                bool pass = result == test.expected;
                if (pass)
                    passed++;
                else
                    failed++;

                std::cout << std::left << std::setw(25) << test.pattern
                          << std::setw(25) << ("\"" + test.text + "\"")
                          << std::setw(10) << (test.expected ? "true" : "false")
                          << std::setw(10) << (result ? "true" : "false")
                          << std::setw(8) << (pass ? "PASS" : "FAIL")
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
