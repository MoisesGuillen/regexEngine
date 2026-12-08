#pragma once
#include <variant>
#include "nodeTypes.hpp"
namespace RegexEngine {

    struct Node {
        using NodeType = std::variant<
            DotNode, CharacterNode, AnyDigitNode, AnyWhiteSpaceNode, AnyWordCharNode, BracketNode >;

        NodeType value{};
    };
}
