#ifndef clox_scanner_h
#define clox_scanner_h

/**
 * \brief An enumeration of all currently supported Tokens
 */
typedef enum {
  // Single-character tokens
  TOKEN_OPEN_PAREN,  //!< '('
  TOKEN_CLOSE_PAREN, //!< '('

  TOKEN_OPEN_BRACE,  //!< '{'
  TOKEN_CLOSE_BRACE, //!< '}'

  TOKEN_DOT,   //!< '.'
  TOKEN_COMMA, //!< ','

  TOKEN_PLUS,  //!< '+'
  TOKEN_MINUS, //!< '-'
  TOKEN_SLASH, //!< '/'
  TOKEN_STAR,  //!< '*'

  // TOKEN_QUESTION, //!< '?' -- added
  // TOKEN_COLON,    //!< ':' -- added

  TOKEN_SEMICOLON, //!< ';'

  // One or two character tokens
  TOKEN_BANG,    //!< '!'
  TOKEN_EQUAL,   //!< '='
  TOKEN_GREATER, //!< '>'
  TOKEN_LESS,    //!< '<'

  // TOKEN_PLUS_PLUS,   //!< "++" -- added
  // TOKEN_MINUS_MINUS, //!< "--" -- added

  // TOKEN_AMP_AMP,   //!< "&&"
  // TOKEN_PIPE_PIPE, //!< "||"

  TOKEN_EQUAL_EQUAL,   //!< "=="
  TOKEN_BANG_EQUAL,    //!< "!="
  TOKEN_GREATER_EQUAL, //!< ">="
  TOKEN_LESS_EQUAL,    //!< "<="

  // Keywords
  TOKEN_TRUE,  //!< "true"
  TOKEN_FALSE, //!< "false"
  // TOKEN_UNDEF, //!< "undef" -- added

  TOKEN_NIL, //!< "nil"
  // TOKEN_NULL, //!< "null"

  TOKEN_IF,   //!< "if"
  TOKEN_ELSE, //!< "else"

  TOKEN_AND, //!< "and"
  TOKEN_OR,  //!< "or'"

  TOKEN_FOR,   //!< "for"
  TOKEN_WHILE, //!< "while"

  TOKEN_CLASS, //!< "class"
  TOKEN_SUPER, //!< "super"
  TOKEN_THIS,  //!< "this"

  TOKEN_FUN, //!< "fun"
  // TOKEN_DEFINE, //!< "define"
  TOKEN_RETURN, //!< "return"
  TOKEN_PRINT,  //!< "print"

  TOKEN_VAR, //!< "var"

  // TOKEN_CHAR, // "char"
  // TOKEN_STR, // "char"

  // TOKEN_INT, // "int"
  // TOKEN_FLOAT, // "float"

  // TOKEN_BOOL, // "bool"

  // Literals
  TOKEN_IDENTIFIER, //!< Any identifier

  TOKEN_NUMBER, //!< Any number
  TOKEN_STRING, //!< "Any string"
  // TOKEN_CHARACTER, // 'Any single character'
  // TOKEN_INTEGER, // Any whole number
  // TOKEN_DECIMAL, // Any decimal number

  // Misc
  TOKEN_ERROR, //!< Any Error
  TOKEN_EOF,   //!< End of file
} TokenType;

/**
 * \brief A structure outlining a Token
 */
typedef struct {
    TokenType type;    //!< What type of Token this is
    const char *start; //!< The start location for the Token
    int length;        //!< The length, in characters, of this Token
    int line;          //!< The line the Token belongs to
} Token;

/**
 * \brief A structure outlining a Scanner
 */
typedef struct {
    const char *start;   //!< A pointer to the most recent starting position of the Scanner
    const char *current; //!< A pointer to the current position of the Scanner
    int line;            //!< The line number the Scanner is currently on; used for error reporting
} Scanner;

/**
 * \brief A function that initialises our Scanner
 *
 * \param source A pointer to the source code the Scanner will initialise upon
 */
void init_scanner(const char *source);

/**
 * \brief A function to scan a single Token
 *
 * \return A created Token
 */
Token scan_token(void);

#endif
