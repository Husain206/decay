#pragma once

#include "../utils/interner.h"

//
// lexer
//

// #define EndOfFile Token eof;  \
//   eof.type = EoF;             \
//   eof.col = col;              \
//   eof.line = line;            \
//   eof.num_is_float = false;   \
//   eof.num_type.val = 0;       \
//   eof.lexeme = "";            \

#define CHECK_RDFILE(filename, src) \
  if(!read_file(filename, &src)){  \
    cerr << "failed read " << filename << "\n";          \
    return 1;                                           \
  }

#define RETURN_SYMBOLS(tokentype, lexeme) \
  t.type = tokentype; t.as.interned_str = intern_string->intern(lexeme); \
  return t;
  
#define MATCH_1_RETURN_SYMBOLS(ch, tokentype, elseTokenType, lexeme, elseLexeme) \
  if(match(ch)){ t.type = tokentype; t.as.interned_str = intern_string->intern(lexeme); } \
  else { t.type = elseTokenType; t.as.interned_str = intern_string->intern(elseLexeme); } \
  return t;

#define MATCH_2_RETURN_SYMBOLS(ch1, ch2, tokentype1, tokentype2, elseTokenType, lexeme1, lexeme2, elseLexeme) \
  if(match(ch1)){ t.type = tokentype1; t.as.interned_str = intern_string->intern(lexeme1); } \
  else if(match(ch2)){ t.type = tokentype2; t.as.interned_str = intern_string->intern(lexeme2); } \
  else { t.type = elseTokenType; t.as.interned_str = intern_string->intern(elseLexeme); } \
  return t;

#define MATCH_DOTDOTDOT_SYMBOL(ch, tokentype, elseTokenType, lexeme, elseLexeme) \
  if(match(ch) && match(ch)){ t.type = tokentype; t.as.interned_str = intern_string->intern(lexeme); }  \
  else { t.type = elseTokenType; t.as.interned_str = intern_string->intern(elseLexeme); } \
  return t;

enum TokenType {
  SUS,
  FUCK,
  SUCK,
  LET,
  RETURN,
  I64,
  F64,
  CHAR,
  IF,
  WHILE,
  TRUE,
  FALSE,
  STRING,
  BOOL,
  NILL,
  LOOP,
  CONTINUE,
  BREAK,
  ELSE,
    
  ID,
  STRING_LIT,
  INT_LIT,
  FLOAT_LIT,  

  OPRN,
  CPRN,
  OCBRK,
  CCBRK,
  OBRK,
  CBRK,
  COLON,
  SEMICOLON,
  COMMA,
  POINTER,
  AMPRESAND,
  DotDotDot,
  DOT,
  QUES,
  BITWISE_RIGHT_SHIFT,
  BITWISE_LEFT_SHIFT,
  BITWISE_OR,
  
  PLUS,
  MINUS,
  MUL,
  DIV,
  MOD,
  EQ,
  EQEQ,
  NOTEQ,
  LT,
  LE,
  GT,
  GE,
  INC,
  DEC,

  PLUSEQ,
  MINUSEQ,
  MULEQ,
  DIVEQ,
  MODEQ,

  AND,
  OR,
  NOT,
  
  ILLEGAL,
  EoF,
};


struct Token {
  TokenType type;
  u32 line, col, lineStart;
  // u32 start, length;
  bool num_is_float = false;
  union {
    i64 val;
    f64 fval;
    u32 interned_id;
    u32 interned_str;
  } as{};
};

struct Lexer {
  
      
  std::vector<Token> tokenize();

  const std::string& src;
  const std::string& filename;
  usize offset;
  u32 line, col, lineStart;
  std::vector<Token> tokens{};
  interner_id* interner;
  interner_id* intern_string;
  Lexer(const std::string& src, interner_id& interner, interner_id& intern_string, const std::string& filename)
  : src(src), offset(0), line(1), col(1), lineStart(0), interner(&interner), intern_string(&intern_string), filename(filename) {}

  void skipWhiteSpace();
  Token symbols();
  Token str();
  Token number();
  Token identifier();
  Token keyword(std::string id, u32 line, u32 col, u32 lineStart);

  inline bool isAtEnd();
  inline char peek();
  inline char peekNext();
  inline char next();
  inline char advance();
  inline bool match(char c);

  void error(const std::string& errormsg);
};

