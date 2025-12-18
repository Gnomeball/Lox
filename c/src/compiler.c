#include <stdio.h>
#include <stdlib.h>

#include "chunk.h"
#include "common.h"
#include "compiler.h"
#include "debug.h"
#include "scanner.h"


// >> Forward References

static void expression(void);
static ParseRule *get_rule(TokenType type);
// static void parse_precedence(Precedence precedence);

// << Forward References


Parser parser;
Chunk *compilingChunk;

static Chunk *currentChunk(void) {
  return compilingChunk;
}


static void error_at(Token *token, const char *message) {
  if (parser.panicMode)
    return;
  parser.panicMode = true;
  fprintf(stderr, "[line %d] Error", token->line);

  if (token->type == TOKEN_EOF) {
    fprintf(stderr, " at end");
  } else if (token->type == TOKEN_ERROR) {
    // Nothing.
  } else {
    fprintf(stderr, " at '%.*s'", token->length, token->start);
  }

  fprintf(stderr, ": %s\n", message);
  parser.hadError = true;
}

static void error(const char *message) {
  error_at(&parser.previous, message);
}

static void error_at_current(const char *message) {
  error_at(&parser.current, message);
}


static void advance(void) {
  parser.previous = parser.current;

  for (;;) {
    parser.current = scan_token();
    if (parser.current.type != TOKEN_ERROR)
      break;

    error_at_current(parser.current.start);
  }
}


static void consume(TokenType type, const char *message) {
  if (parser.current.type == type) {
    advance();
    return;
  }

  error_at_current(message);
}

static void emit_byte(uint8_t byte) {
  write_chunk(currentChunk(), byte, parser.previous.line);
}

static void emit_bytes(uint8_t byte1, uint8_t byte2) {
  emit_byte(byte1);
  emit_byte(byte2);
}


static uint8_t make_constant(Value value) {
  int constant = add_constant(currentChunk(), value);
  if (constant > UINT8_MAX) {
    error("Too many constants in one chunk.");
    return 0;
  }

  return (uint8_t)constant;
}


static void emitConstant(Value value) {
  emit_bytes(OP_CONSTANT, make_constant(value));
}

static void emit_return(void) {
  emit_byte(OP_RETURN);
}


static void end_compiler(void) {
  emit_return();
#ifdef DEBUG_PRINT_CODE
  if (!parser.hadError) {
    disassemble_chunk(currentChunk(), "code");
  }
#endif
}


static void parse_precedence(Precedence precedence) {
  advance();
  ParseFn prefixRule = get_rule(parser.previous.type)->prefix;
  if (prefixRule == NULL) {
    error("Expect expression.");
    return;
  }

  prefixRule();

  while (precedence <= get_rule(parser.current.type)->precedence) {
    advance();
    ParseFn infixRule = get_rule(parser.previous.type)->infix;
    infixRule();
  }
}


static void number(void) {
  double value = strtod(parser.previous.start, NULL);
  emitConstant(NUMBER_VAL(value));
}

static void expression(void) {
  parse_precedence(PREC_ASSIGNMENT);
}

static void binary(void) {
  TokenType operatorType = parser.previous.type;
  ParseRule *rule = get_rule(operatorType);
  parse_precedence((Precedence)(rule->precedence + 1));

  switch (operatorType) {
    case TOKEN_EQUAL_EQUAL: emit_byte(OP_EQUAL_EQUAL); break;
    case TOKEN_BANG_EQUAL: emit_byte(OP_BANG_EQUAL); break;
    case TOKEN_GREATER: emit_byte(OP_GREATER); break;
    case TOKEN_GREATER_EQUAL: emit_byte(OP_GREATER_EQUAL); break;
    case TOKEN_LESS: emit_byte(OP_LESS); break;
    case TOKEN_LESS_EQUAL: emit_byte(OP_LESS_EQUAL); break;
    case TOKEN_PLUS: emit_byte(OP_ADD); break;
    case TOKEN_MINUS: emit_byte(OP_SUBTRACT); break;
    case TOKEN_STAR: emit_byte(OP_MULTIPLY); break;
    case TOKEN_SLASH: emit_byte(OP_DIVIDE); break;
    default: return; // Unreachable.
  }
}

static void literal(void) {
  switch (parser.previous.type) {
    case TOKEN_FALSE: emit_byte(OP_FALSE); break;
    case TOKEN_NIL: emit_byte(OP_NIL); break;
    case TOKEN_TRUE: emit_byte(OP_TRUE); break;
    default: return; // Unreachable.
  }
}

static void unary(void) {
  TokenType operatorType = parser.previous.type;

  // Compile the operand.
  parse_precedence(PREC_UNARY);

  // Emit the operator instruction.
  switch (operatorType) {
    case TOKEN_BANG: emit_byte(OP_NOT); break;
    case TOKEN_MINUS: emit_byte(OP_NEGATE); break;
    default: return; // Unreachable.
  }
}

static void grouping(void) {
  expression();
  consume(TOKEN_CLOSE_PAREN, "Expect ')' after expression.");
}


/**
 * \brief A massive list of all ParseRules and what to do
 */
ParseRule rules[] = {
  // Single-character tokens
  [TOKEN_OPEN_PAREN] = { grouping, NULL, PREC_NONE },
  [TOKEN_CLOSE_PAREN] = { NULL, NULL, PREC_NONE },

  [TOKEN_OPEN_BRACE] = { NULL, NULL, PREC_NONE },
  [TOKEN_CLOSE_BRACE] = { NULL, NULL, PREC_NONE },

  [TOKEN_DOT] = { NULL, NULL, PREC_NONE },
  [TOKEN_COMMA] = { NULL, NULL, PREC_NONE },

  [TOKEN_PLUS] = { NULL, binary, PREC_TERM },
  [TOKEN_MINUS] = { unary, binary, PREC_TERM },
  [TOKEN_SLASH] = { NULL, binary, PREC_FACTOR },
  [TOKEN_STAR] = { NULL, binary, PREC_FACTOR },

  [TOKEN_SEMICOLON] = { NULL, NULL, PREC_NONE },

  // One or two character tokens
  [TOKEN_BANG] = { unary, NULL, PREC_NONE },
  [TOKEN_EQUAL] = { NULL, NULL, PREC_NONE },
  [TOKEN_GREATER] = { NULL, binary, PREC_COMPARISON },
  [TOKEN_LESS] = { NULL, binary, PREC_COMPARISON },

  [TOKEN_EQUAL_EQUAL] = { NULL, binary, PREC_EQUALITY },
  [TOKEN_BANG_EQUAL] = { NULL, binary, PREC_EQUALITY },
  [TOKEN_GREATER_EQUAL] = { NULL, binary, PREC_COMPARISON },
  [TOKEN_LESS_EQUAL] = { NULL, binary, PREC_COMPARISON },

  // Keywords
  [TOKEN_TRUE] = { literal, NULL, PREC_NONE },
  [TOKEN_FALSE] = { literal, NULL, PREC_NONE },

  [TOKEN_NIL] = { literal, NULL, PREC_NONE },

  [TOKEN_IF] = { NULL, NULL, PREC_NONE },
  [TOKEN_ELSE] = { NULL, NULL, PREC_NONE },

  [TOKEN_AND] = { NULL, NULL, PREC_NONE },
  [TOKEN_OR] = { NULL, NULL, PREC_NONE },

  [TOKEN_FOR] = { NULL, NULL, PREC_NONE },
  [TOKEN_WHILE] = { NULL, NULL, PREC_NONE },

  [TOKEN_CLASS] = { NULL, NULL, PREC_NONE },
  [TOKEN_SUPER] = { NULL, NULL, PREC_NONE },
  [TOKEN_THIS] = { NULL, NULL, PREC_NONE },

  [TOKEN_FUN] = { NULL, NULL, PREC_NONE },
  [TOKEN_RETURN] = { NULL, NULL, PREC_NONE },
  [TOKEN_PRINT] = { NULL, NULL, PREC_NONE },

  [TOKEN_VAR] = { NULL, NULL, PREC_NONE },

  // Literals
  [TOKEN_IDENTIFIER] = { NULL, NULL, PREC_NONE },

  [TOKEN_NUMBER] = { number, NULL, PREC_NONE },
  [TOKEN_STRING] = { NULL, NULL, PREC_NONE },

  // Misc
  [TOKEN_ERROR] = { NULL, NULL, PREC_NONE },
  [TOKEN_EOF] = { NULL, NULL, PREC_NONE },
};

static ParseRule *get_rule(TokenType type) {
  return &rules[type];
}


bool compile(const char *source, Chunk *chunk) {
  init_scanner(source);
  compilingChunk = chunk;

  parser.hadError = false;
  parser.panicMode = false;

  advance();
  expression();
  consume(TOKEN_EOF, "Expect end of expression.");

  end_compiler();
  return !parser.hadError;
}
