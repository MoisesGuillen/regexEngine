// REGEX Engine
// Moises Guillen
// 12:00 AM - 12/07/26
#include <iostream>
#include "lexer.hpp"

int main(int argc, char *argv[]) {
    RegexEngine::Lexer lexer { "(ab)+\\d" };
    lexer.tokenize();
    std::cout << "lexer.tokenize() ... SUCCESS!\n";

    return {};
}

// Regex (short for Regular Expression)
// is a sequence of chars that defines a search pattern,
// used primarily for pattern-matching w/ strings
// such as "find and replace" operations or
// validating text formats (emails & phone #s)

// Regex is important because it solves complex
// text-processing problems in a single line of code
// that would otherwise take dozens of lines of manual string manipulation.

// Regex isn't a secret or hidden language; it's a Domain-Specific Language
// (DSL). It feels like unreadable "line noise"
// (^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)
// because it prioritizes extreme compression over human readability.
// Every single punctuation mark (^, $, +, *, ?, ., \) is an operator
// with a strict rule, so stacking them together makes it look like bullshit

// Regex acts as the invisible filter and sorting machine for the modern internet.
// almost every digital system relies on regex behind the scenes to process,
// clean, and route the giant amounts of text generated every second.
// Without regex, SWEs and DEVs, would have to write slow, fragile, custom code
// just to read basic text—meaning the internet
// and modern computing would be drastically slower and buggier.

// • Blocking Hackers (Web Application Firewalls):
// Security systems scan incoming web traffic in real time using regex rules
// to catch SQL injection (' OR 1=1 --) or Cross-Site Scripting (<script>) attacks
// before they ever reach a company's database.

// • Leak Prevention:
// Banks and tech companies run automated regex scanners over their code
// and outgoing emails to catch and block accidental leaks of Social Security numbers,
// credit card numbers, and secret API keys.

// • Cleaning the Internet for AI:
// Before LLMs are trained, massive datasets scraped from the web are cleaned using regex
// to strip out broken HTML tags, spam links, formatting garbage, and personal data.

// • Code and Document Search:
// Whenever you search inside a massive codebase, a PDF, or use tools like grep
// on a Linux server to find a specific needle in millions of lines of text,
// a regex engine is doing the heavy lifting in milliseconds.

// • Data Integrity:
// Every time you sign up for an account, book a flight, or enter a tracking number,
// regex validates that your email has an @ and a domain, your password has a capital
// letter and a symbol, and your zip code is actually 5 digits—preventing garbage data
// from crashing backend databases.

// • Making Programming Languages Work:
// Every programming language (C++, Python, JavaScript) uses regex-based rules
// in its very first step (lexical analysis) to read the text you type and turn it into
// executable software. Without regex and the state-machine math behind it,
// modern compilers and code editors wouldn't function correctly.

// • DNA Sequencing:
// DNA is essentially a massive text string made of four letters (A, C, G, T).
// Biologists use regex-like pattern matching to search genomes for specific
// gene sequences, mutations, and disease markers across billions of base pairs.










