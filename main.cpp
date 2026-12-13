// REGEX Engine
// Moises Guillen
// 10:10 PM - 12/12/26
#include "lexer.hpp"
#include "parser.hpp"
#include "node.hpp"
#include <iostream>
#include <string>
#include <variant>

namespace RegexEngine {

    std::string to_string( const Node& node);

    struct Printer {
        std::string operator()(const DotNode&) const { return "Dot"; }
        std::string operator()(const AnyDigitNode&) const { return "Digit"; }
        std::string operator()(const AnyWhiteSpaceNode&) const { return "Space"; }
        std::string operator()(const AnyWordCharNode&) const { return "Word"; }

        std::string operator()(const LiteralNode& n) const {
            return std::string("Lit(") + n.character + ")";
        }

        std::string operator()( const CharacterClassNode& n) const {
            std::string out = "Class[";
            for ( char c : n.matches ) out += c;
            return out + "]";
        }

        std::string operator()(const StarNode& n) const { return "Star(" + to_string(*n.child) + ")"; }
        std::string operator()(const PlusNode& n) const { return "Plus(" + to_string(*n.child) + ")"; }
        std::string operator()(const QuestionNode& n) const { return "Opt(" + to_string(*n.child) + ")"; }

        std::string operator()( const ConcatNode& n) const {
            return "Concat(" + to_string(*n.left) + ", " + to_string(*n.right) + ")";
        }
    };

    std::string to_string(const Node &node) {
        return std::visit(Printer{}, node.value);
    }
}

int main(int argc, char *argv[]) {

    const char* tests[] = {
        "(ab)+\\d", "a*b?", "[abc]+", "a|b",                     // should parse
         "" // , "()", "a**", "*a", "(ab", "ab)", "[]", "[ab",         // should throw
    };

    for (const char* regex : tests) {
        std::cout << "\"" << regex << "\" -> ";
        try {
            RegexEngine::Lexer lexer{ regex };
            RegexEngine::Parser parser{ lexer.tokenize() };
            auto ast{ parser.parse() };
            std::cout << RegexEngine::to_string(*ast) << '\n';
        } catch ( const std::exception& e) {
            std::cout << "THROWS: " << e.what() << "\n";
        }

    }

    return {};
}











