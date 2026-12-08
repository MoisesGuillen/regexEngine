#pragma once
#include <unordered_set>
#include "nodeFwd.hpp"

namespace RegexEngine {

    struct DotNode{};

    struct CharacterNode {
        char character {};
    };

    struct AnyDigitNode {};

    struct AnyWhiteSpaceNode {};

    struct AnyWordCharNode {};

    struct BracketNode {
        std::unordered_set<char> matches{};
    };

    struct QuestionNode {
        NodePtr child {};
    };

    struct StarNode {
        NodePtr child {};
    };

    struct PlusNode {
        NodePtr child{};
    };

    struct ConcatNode {
        NodePtr left{};
        NodePtr right{};
    };

}
