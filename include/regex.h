#pragma once

#include <string>
#include <memory>

class Regex {
public:
    explicit Regex(const std::string& pattern);

    bool match(const std::string& text);
    bool search(const std::string& text);

private:
    std::string pattern_;
    std::shared_ptr<class NFA> nfa_;
};
