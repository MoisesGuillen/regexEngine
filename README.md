## 🟨 <img src="regexengine-yellow.svg" alt="regexEngine" height="24" valign="middle"> (V1) ⚙️ 🔤

a regex engine built from scratch in C++, following the lexer → parser → matcher pipeline used in compilers & interpreters.

**Status: WIP.** Lexer and parser are DONE. Matcher works for most patterns, but has no backtracking yet.

## 🟨 <img src="why-yellow.svg" alt="Why?" height="24">

Built 2 understand how regex works under the hood instead of treating `std::regex` as a black box, and to get hands-on with recursive descent parsing, AST construction, and the visitor pattern.

## 🟨 <img src="architecture-yellow.svg" alt="ArchiTecture" height="24" valign="middle">

```
Raw regex string → Lexer → Tokens → Parser → AST → Matcher → Match result
```

### 1. Lexer (`lexer.hpp` / `lexer.cpp`) — ✅ Done
Converts a raw regex string into a `std::vector<Token>`.

| Symbol | Token |
|---|---|
| `.` | `Dot` |
| `(` `)` | `LParen` / `RParen` |
| `[` `]` | `LBracket` / `RBracket` |
| `+` `*` `?` | `Plus` / `Star` / `Question` |
| `\d` `\s` `\w` | `AnyDigit` / `AnyWhitespace` / `AnyWordChar` |
| any other char | `Literal` |

Ends every token stream with an `End` sentinel token.

### 2. Parser (`parser.hpp` / `parser.cpp`) — ✅ Done
Recursive descent parser that turns tokens into an AST.

```
concatenation := factor+
factor        := atom ( '*' | '+' | '?' )?
atom          := Literal | . | \d | \s | \w | '(' concatenation ')' | '[' literals ']'
```

- AST nodes (`nodeTypes.hpp`) are stored in a `std::variant` (`node.hpp`)
- Throws on unbalanced `(` `)`, unclosed or empty `[]`, stray quantifiers (`*a`, `a**`), and empty patterns

### 3. Matcher (`matcher.hpp`) — 🔧 IN PROGRESS
Walks the AST with `std::visit` and matches it against an input string.

- Works: literals, `.`, `\d`, `\s`, `\w`, `[...]`, `*`, `+`, `?`, grouping, concatenation
- Known bug: quantifiers are greedy and can't give characters back, so `a*a` on `"aaa"` returns `false` (should be `true`)
- Next: rewrite with continuations so quantifiers can backtrack

## 🟪 <img src="not-supported-purple.svg" alt="Not supported yet" height="24" valign="middle">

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

## Date: Dec 14th, 2026
