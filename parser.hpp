#pragma once
#include <math.h>
#include <vector>

#include "nodeFwd.hpp"
#include "token.hpp"

namespace RegexEngine {
    class Parser {
    public:
        Parser(const std::vector<Token>& tokens)
        : m_tokens(tokens) {}

        NodePtr parse();

    private:
        Token current(std::string_view msg = "Unexpected end.") {
            if (m_current > m_tokens.size() ) {
                throw std::runtime_error(msg.data() );
            }

            return m_tokens[m_current];
        }

        Token advance(std::string_view msg = "Unexpected end.") {
            auto token { current(msg) };
            m_current++;
            return token;
        }

        bool is_at_end() {
            return m_tokens[m_current].type == TokenType::End;
        }

    private:
        const std::vector<Token>& m_tokens;
        size_t m_current {};
    };
}