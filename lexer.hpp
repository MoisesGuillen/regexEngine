#pragma once

#include <string>
#include <string_view>
#include <vector>

#include "token.hpp"

namespace RegexEngine {
    class Lexer {
    public:

    Lexer(std::string_view regex);
        std::vector<Token> tokenize();

    private:
        bool is_at_end() const;
        char advance();

        std::string m_regex{};
        std::size_t m_current{};
        std::vector<Token> m_tokens{};
    };

}
