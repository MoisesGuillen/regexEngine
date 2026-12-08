#pragma once
#include <memory>
// #include "nodeTypes.hpp"
// #include <variant>

namespace RegexEngine {

    struct Node;
    using NodePtr = std::unique_ptr<Node>;

}