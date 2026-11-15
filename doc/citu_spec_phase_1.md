# Citu Language Specification

## 1. Example Programs

### Example 1: init and if-else

Program to find smaller of two numbers

```
int main() shuru
    x medalo 7;
    y medalo 4;
    agar (x < y) shuru
        small medalo x;
    khatam
    warna shuru
        small medalo y;
    khatam
khatam
```

### Example 2: while loop

Doubles a number until it reaches 100 and counts the steps.

```
int main() shuru
    n medalo 1;
    steps medalo 0;
    jabtak (n < 100) shuru
        n medalo (n + n);
        steps medalo (steps + 1);
    khatam
khatam
```

### Example 3: function

A function with if-else inside, called from `main`, followed by a loop.

```
int smaller(int a, int b) shuru
    agar (a < b) shuru
        wapas a;
    khatam
    wapas b;
khatam

int main() shuru
    x medalo 9;
    y medalo 5;
    m medalo smaller(x, y);
    jabtak (m < 8) shuru
        m medalo (m + 1);
    khatam
khatam
```

## 2. Citu Language Grammar

### 2.1 Lexical rules (tokens)

I ignore whitespaces. The language is also case-sensitive.

| Token                   | Meaning                        | Pattern                                 |
| ----------------------- | ------------------------------ | --------------------------------------- |
| `int`                   | type keyword                   | `int`                                   |
| `medalo`                | assignment                     | `medalo`                                |
| `jabtak`                | while                          | `jabtak`                                |
| `agar`                  | if                             | `agar`                                  |
| `warna`                 | else                           | `warna`                                 |
| `wapas`                 | return                         | `wapas`                                 |
| `shuru`                 | `{`                            | `shuru`                                 |
| `khatam`                | `}`                            | `khatam`                                |
| `id`                    | name of a variable or function | letter, then any letters, digits or `_` |
| `num`                   | whole number                   | one or more digits                      |
| `(` `)` `;` `,` `+` `<` | symbols                        | the symbol itself                       |

### 2.2 Syntax rules

Start symbol: `Program`.

```
Program → Funcs
Funcs   → Fn Funcs | ε
Fn      → int id ( Params ) Block
Params  → int id PTail | ε
PTail   → , int id PTail | ε
Block   → shuru Stmts khatam
Stmts   → St Stmts | ε
St      → id medalo Ex ;
St      → jabtak ( Cd ) Block
St      → agar ( Cd ) Block Alt
St      → wapas Ex ;
Alt     → warna Block | ε
Cd      → Ex < Ex
Ex      → Tm ExT
ExT     → + Tm ExT | ε
Tm      → id Cl | num | ( Ex )
Cl      → ( Args ) | ε
Args    → Ex ATail | ε
ATail   → , Ex ATail | ε
```

## 3. Data Structures

### 3.1 Token and token list

The lexer produces one `Token` for every word or symbol in the source file.

| Field    | Example  | Meaning              |
| -------- | -------- | -------------------- |
| `type`   | `MEDALO` | kind of token        |
| `lexeme` | `medalo` | text from the source |
| `line`   | `2`      | line number          |
| `column` | `7`      | column number        |

The token list holds the tokens in source order and ends with an `EOF` token.

### 3.2 Abstract syntax tree (AST)

| Node kind | Fields                           |
| --------- | -------------------------------- |
| `Program` | `functions`                      |
| `Func`    | `name`, `params`, `body`         |
| `Block`   | `statements`                     |
| `Assign`  | `name`, `value`                  |
| `While`   | `cond`, `body`                   |
| `If`      | `cond`, `thenBlock`, `elseBlock` |
| `Return`  | `value`                          |
| `Less`    | `left`, `right`                  |
| `Add`     | `left`, `right`                  |
| `Var`     | `name`                           |
| `Num`     | `value`                          |
| `Call`    | `name`, `args`                   |

### 3.3 Symbol table

The symbol table has two parts, both stored as hash maps (name to entry).

**Function table** (one per program):

| Field        | Meaning                           |
| ------------ | --------------------------------- |
| `name`       | function name                     |
| `paramCount` | number of parameters              |
| `paramNames` | list of parameter names, in order |

**Variable table**:

| Field  | Meaning                                                                                 |
| ------ | --------------------------------------------------------------------------------------- |
| `name` | variable name (the key)                                                                 |
| `kind` | `param` or `local`                                                                      |
| `slot` | number given in order of first appearance (0, 1, 2, ...), used later by code generation |

Both tables support `insert(name, entry)` and `lookup(name)`.

## 4. Intermediate File Format

| Component         | Reads                      | Writes         |
| ----------------- | -------------------------- | -------------- |
| Lexer             | `prog.citu`                | `prog.tokens`  |
| Parser            | `prog.tokens`              | `prog.ast`     |
| Semantic analyzer | `prog.ast`                 | `prog.symbols` |
| Code generator    | `prog.ast`, `prog.symbols` | `prog.ir`      |
| Optimizer         | `prog.ir`                  | `prog.opt.ir`  |

## 5. Git Repository

| Item           | Details                                                |
| -------------- | ------------------------------------------------------ |
| Name           | Muhammad Asim                                          |
| Student ID     | BSCS23210                                              |
| Repository URL | https://github.com/MuhammadAsim786786/compiler_project |
