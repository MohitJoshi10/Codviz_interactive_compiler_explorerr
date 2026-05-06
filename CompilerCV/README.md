# CompilerCV - Educational Compiler with Visualization

An interactive web-based educational compiler that visualizes the compilation process step by step. This project provides a complete C-like compiler with a modern web interface for learning and understanding compiler concepts.

## Features

- **Lexical Analysis**: Token generation and visualization
- **Syntax Analysis**: Abstract Syntax Tree (AST) generation and visualization
- **Semantic Analysis**: Type checking and semantic validation
- **Intermediate Code Generation**: Three-Address Code (TAC) generation
- **Code Execution**: Variable tracking and execution results
- **Symbol Table Management**: Variable scope and symbol tracking
- **Visual AST**: Graphical representation of the syntax tree
- **Interactive Web Interface**: Modern, responsive UI for compilation

## Language Support

The compiler supports a C-like subset with the following features:

### Data Types
- Integer literals
- Variables (identifiers)

### Operations
- Arithmetic: `+`, `-`, `*`, `/`
- Comparison: `>`, `<`, `>=`, `<=`, `==`, `!=`
- Logical: `&&` (AND), `||` (OR), `!` (NOT)
- Assignment: `=`

### Control Structures
- `if-else` statements
- `while` loops
- Code blocks with `{}`

### Example Code
```c
// Basic arithmetic
x = 5;
y = 10;
result = x + y;

// Conditional statement
if (x > y) {
    max = x;
} else {
    max = y;
}

// Loop
counter = 0;
while (counter < 5) {
    counter = counter + 1;
}
```

## Project Structure

```
CompilerCV/
├── app.py              # Flask web application
├── frontend.html       # Web interface
├── compiler            # Compiled compiler executable
├── Makefile           # Build configuration
├── README.md          # This file
├── src/               # Source code
│   ├── main.c         # Main compiler driver
│   ├── lexer.l        # Lexical analyzer specification
│   ├── parser.y       # Grammar specification
│   ├── ast.c/.h       # Abstract Syntax Tree
│   ├── symtab.c/.h    # Symbol Table
│   ├── codegen.c/.h   # Code Generator
│   ├── interpreter.c/.h # Interpreter
│   └── globals.c/.h   # Global definitions
```

## Installation and Setup

### Prerequisites

- **Python 3.7+** with Flask
- **GCC** (for building the compiler)
- **Flex** (lexical analyzer generator)
- **Bison** (parser generator)

### Python Dependencies
```bash
pip install flask flask-cors
```

### Build Tools (Windows)
- **MinGW-w64** or similar GCC toolchain
- **Flex** and **Bison** for Windows

### Building the Compiler

1. **Clone or download the project**
2. **Navigate to the project directory**
3. **Build the compiler**:
   ```bash
   # On Unix/Linux/macOS
   make clean && make
   
   # On Windows (manual build)
   bison -d parser.y
   flex lexer.l
   gcc -Wall -g -c main.c ast.c symtab.c globals.c codegen.c interpreter.c parser.tab.c lex.yy.c
   gcc -Wall -g -o compiler main.o ast.o symtab.o globals.o codegen.o interpreter.o parser.tab.o lex.yy.o
   ```

## Running the Application

### Start the Web Server
```bash
python app.py
```

The server will start on `http://127.0.0.1:5000`

### Using the Web Interface

1. **Open your browser** and navigate to `http://127.0.0.1:5000`
2. **Enter your code** in the text area
3. **Click "Compile & Execute"** to process your code
4. **Explore the tabs** to see different compilation stages:
   - **Tokens**: Lexical analysis output
   - **AST**: Abstract syntax tree structure
   - **Semantics**: Semantic analysis results
   - **TAC**: Three-address code
   - **Execution**: Final variable values
   - **DOT**: Graph representation format
   - **AST Image**: Visual tree representation
   - **Symbol Table**: Variable information

## API Endpoints

### POST /compile
Compiles and executes the provided code.

**Request:**
```json
{
  "code": "x = 5; y = 10; result = x + y;"
}
```

**Response:**
```json
{
  "tokens": "TOKEN: IDENTIFIER x\nTOKEN: T_ASSIGN\n...",
  "ast": "SEQUENCE\n  ASSIGN\n    IDENTIFIER: x\n    NUMBER: 5\n...",
  "semantics": "No semantic errors.",
  "tac": "x = 5\nHALT\ny = 10\nHALT\n...",
  "exec": "x = 5\ny = 10\nresult = 15\n",
  "dot": "digraph AST {\n  node0 [label=\"SEQ\"]\n...",
  "symtab": "result\ny\nx"
}
```

### GET /ast_image
Returns the AST visualization as a PNG image.

## Architecture

### Compiler Pipeline

1. **Lexical Analysis (Lexer)**
   - Tokenizes input source code
   - Identifies keywords, identifiers, literals, operators
   - Implemented using Flex

2. **Syntax Analysis (Parser)**
   - Builds Abstract Syntax Tree (AST)
   - Validates grammar rules
   - Implemented using Bison

3. **Semantic Analysis**
   - Type checking
   - Symbol table validation
   - Scope resolution

4. **Code Generation**
   - Generates Three-Address Code (TAC)
   - Intermediate representation

5. **Execution**
   - Interprets the TAC
   - Tracks variable values
   - Produces execution results

### Web Interface

- **Flask Backend**: Handles compilation requests and serves the web interface
- **HTML/CSS/JavaScript Frontend**: Modern, responsive UI
- **Real-time Compilation**: Instant feedback and visualization
- **Tabbed Interface**: Organized display of compilation stages

## Educational Value

This project is designed for educational purposes and helps students understand:

- **How compilers work** internally
- **Lexical analysis** and tokenization
- **Parsing** and syntax tree construction
- **Semantic analysis** and type checking
- **Intermediate code generation**
- **Code execution** and interpretation
- **Symbol table management**

## Troubleshooting

### Common Issues

1. **Compiler not found error**
   - Ensure the compiler executable is built and in the correct directory
   - Check file permissions

2. **Build errors**
   - Ensure Flex and Bison are installed
   - Check GCC/G++ installation
   - Verify all source files are present

3. **Flask server not starting**
   - Check Python dependencies: `pip install flask flask-cors`
   - Verify port 5000 is not in use

4. **No output generated**
   - Check compiler executable permissions
   - Verify input code syntax
   - Check Flask server logs

### Windows-Specific Issues

- Use MinGW-w64 for GCC
- Install Flex and Bison for Windows
- Ensure all tools are in your PATH

## Contributing

This is an educational project. Feel free to:
- Add new language features
- Improve the web interface
- Add more visualization options
- Fix bugs and issues
- Enhance documentation

## License

This project is provided for educational purposes. Feel free to use and modify for learning and teaching.
