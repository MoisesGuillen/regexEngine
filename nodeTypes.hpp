#pragma once
#include <unordered_set>
#include "nodeFwd.hpp"

namespace RegexEngine {

    struct DotNode{};

    struct LiteralNode {
        char character {};
    };

    struct AnyDigitNode {};

    struct AnyWhiteSpaceNode {};

    struct AnyWordCharNode {};

    struct CharacterClassNode {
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
