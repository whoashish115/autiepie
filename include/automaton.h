#pragma once
#include <memory>
#include <vector>
#include <set>
#include <string>

struct NFAState {
    int symbol;
    NFAState* next1 = nullptr;
    NFAState* next2 = nullptr;

    NFAState(int sym) : symbol(sym) {}
};

struct NFAFragment {
    NFAState* start;
    std::vector<NFAState**> out;
    NFAFragment(NFAState* s, std::vector<NFAState**> o) : start(s), out(o) {}
};
