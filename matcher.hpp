#pragma once
#include <string_view>
#include <variant>
#include <functional>
#include <cctype>
#include <cstddef>

#include "node.hpp"

namespace RegexEngine {

    class Matcher {
        using Cont = std::function<bool(size_t)>;

    public:
        bool match(const Node& ast, std::string_view text) {
            m_text = text;
            return match_node(ast, 0, [&](size_t end_pos) {
                return end_pos == m_text.size();
            });
        }

    private:
        bool match_node(const Node& node, size_t pos, const Cont& k) {
            return std::visit([this, pos, &k](const auto& current) {
                return match_specific(current, pos, k);
            }, node.value);
        }

        bool match_specific(const DotNode&, size_t pos, const Cont& k) {
            if (pos >= m_text.size()) { return false; }
            return k(pos + 1);
        }

        bool match_specific(const LiteralNode& node, size_t pos, const Cont& k) {
            if (pos >= m_text.size() || m_text[pos] != node.character) { return false; }
            return k(pos + 1);
        }

        bool match_specific(const AnyDigitNode&, size_t pos, const Cont& k) {
            if (pos >= m_text.size() || !std::isdigit(static_cast<unsigned char>(m_text[pos]))) { return false; }
            return k(pos + 1);
        }

        bool match_specific(const AnyWhiteSpaceNode&, size_t pos, const Cont& k) {
            if (pos >= m_text.size() || !std::isspace(static_cast<unsigned char>(m_text[pos]))) { return false; }
            return k(pos + 1);
        }

        bool match_specific(const AnyWordCharNode&, size_t pos, const Cont& k) {
            if (pos >= m_text.size()) { return false; }
            unsigned char ch = static_cast<unsigned char>(m_text[pos]);
            if (!(std::isalnum(ch) || ch == '_')) { return false; }
            return k(pos + 1);
        }

        bool match_specific(const CharacterClassNode& node, size_t pos, const Cont& k) {
            if (pos >= m_text.size() || !node.matches.contains(m_text[pos])) { return false; }
            return k(pos + 1);
        }

        bool match_specific(const ConcatNode& node, size_t pos, const Cont& k) {
            return match_node(*node.left, pos, [&](size_t mid) {
                return match_node(*node.right, mid, k);
            });
        }

        bool match_specific(const QuestionNode& node, size_t pos, const Cont& k) {
            if (match_node(*node.child, pos, k)) { return true; }
            return k(pos);
        }

        bool match_star(const Node& child, size_t pos, const Cont& k) {
            auto more = [&](size_t next_pos) {
                if (next_pos == pos) { return k(next_pos); }
                return match_star(child, next_pos, k);
            };
            if (match_node(child, pos, more)) { return true; }
            return k(pos);
        }

        bool match_specific(const StarNode& node, size_t pos, const Cont& k) {
            return match_star(*node.child, pos, k);
        }

        bool match_specific(const PlusNode& node, size_t pos, const Cont& k) {
            return match_node(*node.child, pos, [&](size_t next_pos) {
                return match_star(*node.child, next_pos, k);
            });
        }

    private:
        std::string_view m_text{};
    };
}