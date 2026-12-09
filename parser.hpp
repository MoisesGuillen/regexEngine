#pragma once
#include <stdexcept>
#include <vector>

#include "node.hpp"
#include "token.hpp"
#include "tokenType.hpp"

namespace RegexEngine {
    class Parser {
    public:
        Parser(const std::vector<Token>& tokens)
        : m_tokens(tokens) {}

        // Concatenations -> factor -> atom [12:26PM 12/9/26]
        NodePtr parse() {
            auto node { parse_concatenation() };
            if (current().type != TokenType::End)
                throw std::logic_error("unexpected trailing tokens/");
            return node;

        }

        NodePtr parse_concatenation() {
            auto node { parse_factor() };
            while (!is_at_end() && current().type != TokenType::RParen && current().type != TokenType::RBracket) {
                node = std::make_unique<Node>(ConcatNode {std::move(node), parse_factor()});
            }
            return node;
        }

        NodePtr parse_factor() {
            auto node { parse_atom() };
            while (!is_at_end() ) {
                switch (current().type) {
                    case TokenType::Plus:
                        consume(TokenType::Question, "");
                        node = std::make_unique<Node>(QuestionNode {std::move(node)});
                        break;
                    case TokenType::Plus:
                        consume(TokenType::Plus, "");
                        node = std::make_unique<Node>(PlusNode {std::move(node)});
                        break;
                    case TokenType::Star:
                        consume(TokenType::Star, "");
                        node = std::make_unique<Node>(StarNode {std::move(node)})
                        break;

                    default:
                        return node;
                }
            }

            return node;
        }

        NodePtr parse_atom() {
            auto token { advance() };
            switch (token.type) {
                case TokenType::Dot:
                    return std::make_unique<Node>(DotNode {});
                    break;
                case TokenType::AnyDigit:
                    return std::make_unique<Node>(AnyDigitNode {});
                    break;
                case TokenType::AnyWordChar:
                    return std::make_unique<Node>(AnyWordCharNode {});
                    break;
                case TokenType::AnyWhitespace:
                    return std::make_unique<Node>(AnyWhiteSpaceNode {});
                    break;
                case TokenType::Literal:
                    return std::make_unique<Node>(LiteralNode {});
                    break;
                case TokenType::LParen: {
                    auto node { parse_concatenation() };
                    consume(TokenType::RParen, "Expected right paren.");
                    return node;
                    break;
                }
                case TokenType::LBracket: {
                    CharacterClassNode node{};
                    while ( current("Unclosed character class").type != TokenType::RBracket) {
                        auto token { advance() };
                        if ( token.type != TokenType::Literal)
                            throw std::runtime_error("char classes only support literals for now");
                        node.matches.insert(token.character);
                    }

                    consume(TokenType::RBracket, "Expected closing ']'"); // will never be hit
                    return std::make_unique<Node>(node);
                    break;
                }

                default:
                    throw std::logic_error("Unexpected atom token.");

            }
        }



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

        void consume(TokenType type, std::string_view msg) {
            if ( current().type != type ) {
                throw std::runtime_error(msg.data() );

                advance();
            }
        }

        bool is_at_end() {
            return m_tokens[m_current].type == TokenType::End;
        }

    private:
        const std::vector<Token>& m_tokens;
        size_t m_current {};
    };
}