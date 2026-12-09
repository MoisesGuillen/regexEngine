#pragma once
#include <variant>
#include "nodeTypes.hpp"
namespace RegexEngine {

    struct Node {
        using NodeType = std::variant<
            DotNode, LiteralNode, AnyDigitNode, AnyWhiteSpaceNode, AnyWordCharNode,
            CharacterClassNode, StarNode, PlusNode, QuestionNode, ConcatNode >;

        NodeType value{};
    };
}
