#pragma once
#include <string_view>
#include <variant>
#include <cctype>
#include <string>

#include "node.hpp"

namespace RegexEngine {

    class Matcher {

    public:
        bool match( const Node& ast, std::string_view text) {
            m_text = text;
            m_pos = 0;

            if (!match_node(ast))
                return false;

            return is_at_end();
        }
    private:
        bool match_node(const Node& node) {
            return std::visit([this]( const auto& current) {
                return match_specific(current);

            },
            node.value);
        }

        bool match_specific(const DotNode& node) {
            if (is_at_end())
                return false;

            advance();
            return true;
        }
        bool match_specific(const LiteralNode& node) {
            if (is_at_end() ||  current() != node.character)
                return false;

            advance();
            return true;
        }
        bool match_specific(const AnyDigitNode& node) {
            if (is_at_end() || !std::isdigit( static_cast<unsigned char>(current())))
                return false;

            advance();
            return true;
        }
        bool match_specific(const AnyWhiteSpaceNode& node) {
            if (is_at_end() || !std::isspace(static_cast<unsigned char> (current() )))
                return false;

            advance();
            return true;
        }
        bool match_specific(const AnyWordCharNode& node) {

            if (is_at_end())
                return false;

            unsigned char ch = static_cast<unsigned char>(current());

            if ( !(std::isalnum(ch) || ch == '_'))
                return false;

            advance();
            return true;
        }
        bool match_specific(const CharacterClassNode& node) {
            if (is_at_end() || !node.matches.contains(current()))
                return false;

            advance();
            return true;
        }
        bool match_specific(const StarNode& node) {
            while (try_match_repetitions(*node.child)) { }
            return true;
        }
        bool match_specific(const PlusNode& node) {
            if (!try_match_repetitions(*node.child))
                return false;

            while (try_match_repetitions(*node.child)) { }
                return true;
        }
        bool match_specific(const QuestionNode& node) {
            try_match_repetitions(*node.child);
            return true;

        }

        bool match_specific(const ConcatNode& node) {

            size_t start { m_pos };

            if (!match_node(*node.left)) {
                m_pos = start;
                return false;
            }

            if (!match_node(*node.right)) {
                m_pos = start;
                return false;
            }

            return true;

        }

        bool try_match_repetitions(const Node& child) {
            size_t start { m_pos };

            if (!match_node(child)) {
                m_pos = start;
                return false;
            }

            if (m_pos == start)
                return false;

            return true;
        }

    private:
        bool is_at_end() const{ return m_pos >= m_text.size(); }
        char current() const{ return m_text[m_pos]; }
        void advance(){ m_pos++; }

    private:
        std::string m_text;
        size_t m_pos{};

    };
}
