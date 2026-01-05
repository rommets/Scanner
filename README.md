# C++ Lexical Analyzer (Scanner)

This project implements a **lexical analyzer (scanner)** in C++, designed to tokenize C++ source code into its fundamental components. It serves as the initial stage of a compiler or interpreter, identifying meaningful sequences of characters such as keywords, identifiers, operators, literals, and comments.

---

## Features

- **Token Classification:** Recognizes keywords, identifiers, integers, floats, operators, strings, comments, and separators.  
- **Operator Handling:** Supports single and multi-character operators (`<=`, `>=`, `++`, `--`, `+=`, etc.).  
- **Comment Parsing:** Handles both single-line (`//`) and multi-line (`/* */`) comments.  
- **Error Detection:** Detects unclosed strings and comments, as well as invalid characters.  
- **Whitespace and Line Handling:** Ignores irrelevant spaces and handles carriage return inconsistencies.

---

## Academic Purpose

This project demonstrates fundamental concepts in **compiler construction**, including:

- Lexical analysis  
- Tokenization strategies  
- Pattern recognition for programming language syntax  
- Basic error handling during scanning

---

## Usage

1. Compile the program with a standard C++ compiler:  
   ```bash
   g++ scanner.cpp -o scanner
Perfect 😎 Alright, here’s a polished **GitHub-ready Markdown version** for your README:

````markdown
# C++ Lexical Analyzer (Scanner)

This project implements a **lexical analyzer (scanner)** in C++, designed to tokenize C++ source code into its fundamental components. It serves as the initial stage of a compiler or interpreter, identifying meaningful sequences of characters such as keywords, identifiers, operators, literals, and comments.

---

## Features

- **Token Classification:** Recognizes keywords, identifiers, integers, floats, operators, strings, comments, and separators.  
- **Operator Handling:** Supports single and multi-character operators (`<=`, `>=`, `++`, `--`, `+=`, etc.).  
- **Comment Parsing:** Handles both single-line (`//`) and multi-line (`/* */`) comments.  
- **Error Detection:** Detects unclosed strings and comments, as well as invalid characters.  
- **Whitespace and Line Handling:** Ignores irrelevant spaces and handles carriage return inconsistencies.

---

## Academic Purpose

This project demonstrates fundamental concepts in **compiler construction**, including:

- Lexical analysis  
- Tokenization strategies  
- Pattern recognition for programming language syntax  
- Basic error handling during scanning

---

## Usage

1. Compile the program with a standard C++ compiler:  
   ```bash
   g++ scanner.cpp -o scanner
````

2. Run the executable:

   ```bash
   ./scanner
   ```
3. Enter or paste C++ code; the program outputs the detected tokens line by line.

---

## Example

Input:

```cpp
int main() { int x = 42; cout << x; }
```

Output:

```
KEYWORD(int)
ID(main)
SEPARATOR(()
SEPARATOR())
SEPARATOR({)
KEYWORD(int)
ID(x)
OP(=)
INT(42)
SEPARATOR(;)
ID(cout)
OP(<)
OP(<)
ID(x)
SEPARATOR(;)
SEPARATOR(})
```

---

## Future Extensions

* Support more complex C++ operators and keywords
* Integrate into a full compiler pipeline
* Serve as an educational tool for learning lexical analysis

```
