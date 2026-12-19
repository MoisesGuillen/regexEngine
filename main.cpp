// REGEX Engine
// Moises Guillen
// 11:11 PM - 12/18/26
#include <iostream>
#include <string_view>
#include "lexer.hpp"
#include "matcher.hpp"
#include "parser.hpp"

int main(int argc, char *argv[]) {
    
    // Tip : Edit `pattern` and the strings in `for (...)`
    // to test your own regex and inputs :D

    //std::string_view pattern{ "[cde](ab)+\\d" };
    std::string_view pattern{ "(a*)*b" };

    RegexEngine::Lexer lexer { pattern };

    RegexEngine::Parser parser { lexer.tokenize() };

    auto ast { parser.parse() };
    RegexEngine::Matcher matcher {};

    for (std::string_view text : { "aaac" }) {
        std::cout << pattern << "  vs  " << text << "  ->  "
            << std::boolalpha << matcher.match(*ast, text) << "\n" ;
    }


    return {};
}

