#pragma once
#include <cstddef>
#include <string_view>
#include <utility>
#include <vector>

#include "nodeFwd.hpp"
#include "token.hpp"

namespace RegexEngine {
    class Parser {
    public:
        explicit Parser(std::vector<Token> tokens)
            : m_tokens(std::move(tokens)) {}

        NodePtr parse();

    private:
        NodePtr parse_concatenation();
        NodePtr parse_factor();
        NodePtr parse_atom();
        NodePtr parse_char_class();

        const Token& current() const;
        Token advance();
        void consume(TokenType type, std::string_view msg);

        std::vector<Token> m_tokens{};
        std::size_t m_current{};
    };
}