# regexEngine ⚙️ 🔤

A regex engine built from scratch in C++, following the lexer → parser → matcher pipeline used in compilers and interpreters.

**Status: V1 complete.** Lexer, parser, and backtracking matcher all work.

## Why?

Built to understand how regex works under the hood instead of treating `std::regex` as a black box, and to get hands-on with recursive descent parsing, AST construction, and the visitor pattern.

## Architecture

```
Raw regex string → Lexer → Tokens → Parser → AST → Matcher → Match result
```

### 1. Lexer (`lexer.hpp` / `lexer.cpp`)
Converts a raw regex string into a `std::vector<Token>`.

| Symbol | Token |
|---|---|
| `.` | `Dot` |
| `(` `)` | `LParen` / `RParen` |
| `[` `]` | `LBracket` / `RBracket` |
| `+` `*` `?` | `Plus` / `Star` / `Question` |
| `\d` `\s` `\w` | `AnyDigit` / `AnyWhitespace` / `AnyWordChar` |
| any other char | `Literal` |

Every token stream ends with an `End` sentinel token.

### 2. Parser (`parser.hpp` / `parser.cpp`)
Recursive descent parser that turns tokens into an AST.

```
concatenation := factor+
factor        := atom ( '*' | '+' | '?' )?
atom          := Literal | . | \d | \s | \w | '(' concatenation ')' | '[' literals ']'
```

- AST nodes (`nodeTypes.hpp`) are stored in a `std::variant` (`node.hpp`)
- Throws on unbalanced `(` `)`, unclosed or empty `[]`, stray quantifiers (`*a`, `a**`), and empty patterns

### 3. Matcher (`matcher.hpp`)
Walks the AST with `std::visit` and matches it against an input string.

- Uses continuation-passing: each node receives a position and a callback ("does the rest of the pattern match from here?")
- Quantifiers (`*`, `+`, `?`) are greedy but backtrack, so `a*a` matches `"aa"`
- Guards against infinite loops on empty matches, e.g. `(a*)*b`
- Recursion depth grows with input length, so very long inputs can overflow the stack

## Not supported yet

- Alternation (`|`)
- Ranges and negation in classes (`[a-z]`, `[^a]`)
- `\d` `\s` `\w` inside `[]`
- Anchors (`^` `$`), `{n,m}`, capture groups, and escapes like `\n` `\t`

## Example

```cpp
RegexEngine::Lexer lexer{ "[cde](ab)+\\d" };
RegexEngine::Parser parser{ lexer.tokenize() };
auto ast{ parser.parse() };

RegexEngine::Matcher matcher{};
bool ok = matcher.match(*ast, "cabab2");   // true
```

## Build

```bash
g++ -std=c++26 main.cpp lexer.cpp parser.cpp -o regex_engine
./regex_engine
```

Or with CMake:

```bash
cmake -B build && cmake --build build
```

## Author

Moises Guillen

## Date: Dec 18th, 2026
