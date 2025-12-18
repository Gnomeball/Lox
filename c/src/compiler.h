#ifndef clox_compiler_h
#define clox_compiler_h

#include "scanner.h"
#include "vm.h"

typedef struct {
    Token current;  //!<  The current Token
    Token previous; //!< The previous Token
    bool hadError;  //!< True if the Parser has encounted an error
    bool panicMode; //!< True if the Parser is in panic mode (skipping Tokens)
} Parser;

/**
 * \brief An enumeration of Precedence levels, lowest to highest
 */
typedef enum {
  PREC_NONE,
  PREC_ASSIGNMENT, // =
  // PREC_CONDITIONAL, //!< ?:
  PREC_OR,         // or
  PREC_AND,        // and
  PREC_EQUALITY,   // == !=
  PREC_COMPARISON, // < > <= >=
  PREC_TERM,       // + -
  PREC_FACTOR,     // * /
  PREC_UNARY,      // ! -
  PREC_CALL,       // . ()
  PREC_PRIMARY
} Precedence;

// It's a function pointer!
typedef void (*ParseFn)(void);

/**
 * \brief A structure outlining a ParseRule
 */
typedef struct {
    ParseFn prefix;        //!< The rule to expect prefixing this operator, if any
    ParseFn infix;         //!< The rule to expect infixing this operator, if any
    Precedence precedence; //!< The precedence of this operator
} ParseRule;

/**
 * \brief A function to compile source code
 *
 * \param source A pointer to the source code to compile
 * \param chunk The Chunk to compile
 */
bool compile(const char *source, Chunk *chunk);

#endif
