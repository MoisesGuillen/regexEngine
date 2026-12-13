#include "parser.hpp"

#include <stdexcept>
#include <string>

#include "node.hpp"

namespace RegexEngine {

    NodePtr Parser::parse() {
        auto node{ parse_concatenation() };
        if (current().type != TokenType::End)
            throw std::runtime_error("Unexpected trailing token.");
        return node;
    }

    NodePtr Parser::parse_concatenation() {
        auto node{ parse_factor() };
        while (current().type != TokenType::End &&
               current().type != TokenType::RParen) {
            auto right{ parse_factor() };
            node = std::make_unique<Node>(ConcatNode{ std::move(node), std::move(right) });
        }
        return node;
    }

    NodePtr Parser::parse_factor() {
        auto node{ parse_atom() };
        switch (current().type) {
            case TokenType::Star:
                advance();
                return std::make_unique<Node>(StarNode{ std::move(node) });
            case TokenType::Plus:
                advance();
                return std::make_unique<Node>(PlusNode{ std::move(node) });
            case TokenType::Question:
                advance();
                return std::make_unique<Node>(QuestionNode{ std::move(node) });
            default:
                return node;
        }
    }

    NodePtr Parser::parse_atom() {
        auto token{ advance() };
        switch (token.type) {
            case TokenType::Dot:
                return std::make_unique<Node>(DotNode{});
            case TokenType::AnyDigit:
                return std::make_unique<Node>(AnyDigitNode{});
            case TokenType::AnyWhitespace:
                return std::make_unique<Node>(AnyWhiteSpaceNode{});
            case TokenType::AnyWordChar:
                return std::make_unique<Node>(AnyWordCharNode{});
            case TokenType::Literal:
                return std::make_unique<Node>(LiteralNode{ token.character });
            case TokenType::LParen: {
                auto node{ parse_concatenation() };
                consume(TokenType::RParen, "Expected ')'.");
                return node;
            }
            case TokenType::LBracket:
                return parse_char_class();
            default:
                throw std::runtime_error("Unexpected token.");
        }
    }

    NodePtr Parser::parse_char_class() {
        CharacterClassNode cls{};
        while (current().type != TokenType::RBracket) {
            if (current().type == TokenType::End)
                throw std::runtime_error("Unclosed character class.");
            auto token{ advance() };
            if (token.type == TokenType::AnyDigit ||
                token.type == TokenType::AnyWhitespace ||
                token.type == TokenType::AnyWordChar)
                throw std::runtime_error("\\d \\s \\w inside [] not supported yet.");
            cls.matches.insert(token.character); // '.', '*', '(' etc. are plain chars in here
        }
        if (cls.matches.empty())
            throw std::runtime_error("Empty character class.");
        advance(); // the ']'
        return std::make_unique<Node>(std::move(cls));
    }

    const Token& Parser::current() const {
        if (m_current >= m_tokens.size())
            throw std::runtime_error("Unexpected end of tokens.");
        return m_tokens[m_current];
    }

    Token Parser::advance() {
        auto token{ current() };
        ++m_current;
        return token;
    }

    void Parser::consume(TokenType type, std::string_view msg) {
        if (current().type != type)
            throw std::runtime_error(std::string(msg));
        advance();
    }
}