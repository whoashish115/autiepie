#include <iostream>
#include <string>
#include "regex.h"

static int failures = 0;

static void check_match(const std::string &pattern, const std::string &text, bool expected)
{
    bool got = false;
    std::string error;

    try
    {
        Regex r(pattern);
        got = r.match(text);
    }
    catch (const std::exception &e)
    {
        error = e.what();
    }

    bool ok = error.empty() && got == expected;
    if (!ok)
        failures++;

    std::cout << (ok ? "ok   " : "FAIL ")
              << "match(\"" << pattern << "\", \"" << text << "\") expected "
              << (expected ? "true" : "false");

    if (!error.empty())
        std::cout << " but threw: " << error;
    else
        std::cout << ", got " << (got ? "true" : "false");

    std::cout << std::endl;
}

static void check_search(const std::string &pattern, const std::string &text, bool expected)
{
    bool got = false;
    std::string error;

    try
    {
        Regex r(pattern);
        got = r.search(text);
    }
    catch (const std::exception &e)
    {
        error = e.what();
    }

    bool ok = error.empty() && got == expected;
    if (!ok)
        failures++;

    std::cout << (ok ? "ok   " : "FAIL ")
              << "search(\"" << pattern << "\", \"" << text << "\") expected "
              << (expected ? "true" : "false");

    if (!error.empty())
        std::cout << " but threw: " << error;
    else
        std::cout << ", got " << (got ? "true" : "false");

    std::cout << std::endl;
}

static void check_rejected(const std::string &pattern)
{
    bool threw = false;

    try
    {
        Regex r(pattern);
    }
    catch (const std::exception &)
    {
        threw = true;
    }

    if (!threw)
        failures++;

    std::cout << (threw ? "ok   " : "FAIL ")
              << "rejected(\"" << pattern << "\")" << std::endl;
}

int main()
{
    check_match("cat|dog|bird", "dog", true);
    check_match("cat|dog|bird", "fish", false);
    check_match("colou?r", "colour", true);
    check_match("colou?r", "color", true);
    check_match("[a-z]+[0-9]+", "abc123", true);
    check_match("[a-z]+[0-9]+", "123abc", false);
    check_match("[^aeiou]", "k", true);
    check_match("[^aeiou]", "e", false);
    check_match("^hello$", "hello", true);
    check_match("^hello$", "hello there", false);
    check_match("(ab)+", "ababab", true);
    check_match("(ab)+", "aba", false);
    check_match("a.c", "a c", true);
    check_match("`*", "*", true);
    check_match("", "", true);
    check_match("", "a", false);

    check_search("ab", "xyzabdef", true);
    check_search("ab", "xyz", false);
    check_search("[0-9]+", "order 66 confirmed", true);
    check_search("[0-9]+$", "order 66", true);
    check_search("^order", "order 66", true);

    check_rejected("*");
    check_rejected(")");
    check_rejected("(a");
    check_rejected("[a");
    check_rejected("`z");

    std::cout << std::endl;
    if (failures == 0)
        std::cout << "all checks passed" << std::endl;
    else
        std::cout << failures << " check(s) failed" << std::endl;

    return failures == 0 ? 0 : 1;
}
