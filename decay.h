#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <ostream>
#include <sstream>
#include <vector>
#include <string>
#include <unordered_map>
#include <string_view>
#include <cctype>

using namespace std;

/* unsinged */
#define usize size_t 
#define u8    uint8_t 
#define u16   uint16_t 
#define u32   uint32_t 
#define u64   uint64_t
#define uint  unsigned int 

/* singed */
#define i8    int8_t
#define i16   int16_t 
#define i32   int32_t
#define i64   int64_t 

#define f64   double


//
// file
// 

static bool read_file(const string filename, string* source){
  if(filename.size() < 4 || filename.substr(filename.size() - 4) != ".dcy"){
    cerr << "file extension must end with '.dcy'\n";
    return false;
  }
  ifstream file(filename);
  if(!file.is_open()){
    cerr << "\033[31mError:\033[0m Could not open file '" << filename << "'\n";
    return false;
  }
  ostringstream buf;
  buf << file.rdbuf();
  *source = buf.str();
  return true;
}
 
//
// interner
// 

struct interner_id {
  std::unordered_map<string, u32> pool;
  std::vector<string> from_id;
  
   u32 intern(const string& str){
    auto it = pool.find(str);
    if(it != pool.end()) return it->second;
    u32 id = (u32)from_id.size();
    from_id.push_back(str);
    pool.emplace(from_id.back(), id);
    return id;
  }

  string_view view(const u32 id) {
    return (id < from_id.size()) ? std::string_view(from_id[id]) : std::string_view{};
  }
};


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
    cerr << "failed read" << filename << "\n";          \
    return 1;                                           \
  }

#define RETURN_SYMBOLS(tokentype, lexeme) \
  return {tokentype, lexeme, l, c, lstrt}
  
#define MATCH_1_RETURN_SYMBOLS(ch, tokentype, elseTokenType, lexeme, elseLexeme) \
  if(match(ch)) return {tokentype, lexeme, l, c, lstrt}; \
  else return {elseTokenType, elseLexeme, l, c, lstrt}

#define MATCH_2_RETURN_SYMBOLS(ch1, ch2, tokentype1, tokentype2, elseTokenType, lexeme1, lexeme2, elseLexeme) \
  if(match(ch1)) return {tokentype1, lexeme1, l, c, lstrt}; \
  else if(match(ch2)) return {tokentype2, lexeme2, l, c, lstrt}; \
  else return {elseTokenType, elseLexeme, l, c, lstrt}
  
#define MATCH_DOTDOTDOT_SYMBOL(ch, tokentype, elseTokenType, lexeme, elseLexeme) \
  if(match(ch) && match(ch)) return { tokentype, lexeme, l, c, lstrt}; \
  else return {elseTokenType, elseLexeme, l, c, lstrt};

enum TokenType {
  SUS,
  FUCK,
  RETURN,
  I64,
  F64,
  CHAR,
  IF,
  WHILE,
  PRINTF,
  TRUE,
  FALSE,
  STRING,
  NILL,
  LOOP,
  CONTINUE,
  BREAK,
    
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
  POW,

  AND,
  OR,
  NOT,
  
  ILLEGAL,
  EoF,
};

static const char* token_name(TokenType t) {
  switch (t) {
    case SUS: return "SUS";
    case FUCK: return "FUCK";
    case RETURN: return "RETURN";
    case I64: return "I64";
    case F64: return "F64";
    case CHAR: return "CHAR";
    case IF: return "IF";
    case WHILE: return "WHILE";
    case PRINTF: return "PRINTF";
    case TRUE: return "TRUE";
    case FALSE: return "FALSE";
    case STRING: return "STRING";
    case NILL: return "NILL";
    case LOOP: return "LOOP";
    case CONTINUE: return "CONTINUE";
    case BREAK: return "BREAK";
    // case NUMBER: return "NUMBER";
    case ID: return "ID";
    case OPRN: return "OPRN";
    case CPRN: return "CPRN";
    case OCBRK: return "OCBRK";
    case CCBRK: return "CCBRK";
    case OBRK: return "OBRK";
    case CBRK: return "CBRK";
    case COLON: return "COLON";
    case SEMICOLON: return "SEMICOLON";
    case COMMA: return "COMMA";
    case POINTER: return "POINTER";
    case AMPRESAND: return "AMPRESAND";
    case DotDotDot: return "DotDotDot";
    case STRING_LIT: return "STRING_LIT";
    case INT_LIT: return "INT_LIT";
    case FLOAT_LIT: return "FLOAT_LIT";
    case DOT: return "DOT";
    case QUES: return "QUES";
    case BITWISE_RIGHT_SHIFT: return "BITWISE_RIGHT_SHIFT";
    case BITWISE_LEFT_SHIFT: return "BITWISE_LEFT_SHIFT";
    case BITWISE_OR: return "BITWISE_OR";
    case PLUS: return "PLUS";
    case MINUS: return "MINUS";
    case MUL: return "MUL";
    case DIV: return "DIV";
    case MOD: return "MOD";
    case EQ: return "EQ";
    case EQEQ: return "EQEQ";
    case NOTEQ: return "NOTEQ";
    case LT: return "LT";
    case LE: return "LE";
    case GT: return "GT";
    case GE: return "GE";
    case INC: return "INC";
    case DEC: return "DEC";
    case PLUSEQ: return "PLUSEQ";
    case MINUSEQ: return "MINUSEQ";
    case MULEQ: return "MULEQ";
    case DIVEQ: return "DIVEQ";
    case MODEQ: return "MODEQ";
    case POW: return "POW";
    case AND: return "AND";
    case OR: return "OR";
    case NOT: return "NOT";
    case ILLEGAL: return "ILLEGAL";
    case EoF: return "EoF";
  }
  return "UNKNOWN";
}


struct Token {
  TokenType type;
  string lexeme;
  u32 line, col, lineStart;
  // u32 start, length;
  bool num_is_float = false;
  union {
    i64 val;
    f64 fval;
    u32 interned_id;
  } as{};
};

struct Lexer {
  
      
  vector<Token> tokenize();

  string src;
  usize offset;
  u32 line, col, lineStart;
  vector<Token> tokens{};
  interner_id* interner;
  Lexer(string src, interner_id& interner) : src(src), offset(0), line(1), col(1), lineStart(0), interner(&interner) {}

  void skipWhiteSpace();
  Token symbols();
  Token str();
  Token number();
  Token identifier();
  Token keyword(string id, u32 line, u32 col);

  inline bool isAtEnd();
  inline char peek();
  inline char peekNext();
  inline char next();
  inline char advance();
  inline bool match(char c);

  void error(const string& errormsg);
};

//
// AST
//


#define MAKE_EXPR(exprkind, token) Expr* expr = make_expr(exprkind, token)

enum ExprKind {
  E_INT,
  E_FLOAT,
  E_STRING,
  E_BOOL,
  E_NIL,
  E_ID,
  E_UNARY,
  E_BINARY,
  E_ASSIGN,
  E_CALL,
};

enum BinaryOp {
  B_PLUS,
  B_MINUS,
  B_MUL,
  B_DIV,
  B_MOD,
  B_EQEQ,
  B_NOTEQ,
  B_LT,
  B_LE,
  B_GT,
  B_GE,
  B_PLUSEQ,
  B_MINUSEQ,
  B_MULEQ,
  B_DIVEQ,
  B_MODEQ,
};

enum UnaryOp {
  U_NEG,
  U_NOT,
  U_POS,
};

struct Expr {
  ExprKind tag;
  Token token;
  string lexeme;
  
  union {
    i64 int_val;
    f64 float_val;
    bool bool_val;
    u32 interned_id;
    // u32 string_id;

    struct {
      UnaryOp op;
      Expr* expr;
    } unary;

    struct {
      BinaryOp op;
      Expr* left;
      Expr* right;
    } binary;

    struct {
      Expr* left;
      Expr* right;
    } assign;

    struct {
      Expr* callee;
      vector<Expr*>* args;
    } call;
  } as{};

  static Expr* make_expr(ExprKind kind, Token tok);
  static Expr* make_int_expr(Token tok, i64 v);
  static Expr* make_float_expr(Token tok, f64 v);
  static Expr* make_bool_expr(Token tok, bool v);
  static Expr* make_id_expr(Token tok, u32 id);
  static Expr* make_string_expr(Token tok, string str);
  static Expr* make_unary_expr(Token op, Expr* rhs);
  static Expr* make_binary_expr(Expr* lhs, Token op, Expr* rhs);
  static Expr* make_assign_expr(Expr* left, Token op, Expr* rhs);
  static Expr* make_call_expr(Expr* callee, Token tok, vector<Expr*>* args);
  static Expr* make_nil_expr(Token tok);
  void ast_free_expr(Expr* e);
  void printExpr(Expr* e, interner_id* id, u16 i = 0);

};

enum TypeKind {
  T_I64,
  T_F64,
  T_STRING,
  T_CHAR,
  T_BOOL,
  T_NIL,
  T_POINTER,
  T_ARRAY,
  T_CUSTOM,
};

struct TypeExpr {
  TypeKind type;
  Token token;
  TypeExpr* base = nullptr; // for pointers/arrays
  u32 interner_id = 0; // for custom types
};

enum StmtKind {
  EXPR_STMT,
  S_VAR,
  S_BLOCK,
  S_IF,
  S_WHILE,
  S_LOOP,
  S_BREAK,
  S_CONTINUE,
  S_RETURN,
};

struct Stmt {
  StmtKind kind;
  Token token;
  Expr* expr{nullptr};
  Expr* expr2{nullptr};
  Stmt* body{nullptr};
  Stmt* else_body{nullptr};
  vector<Stmt*> stmts{};
};

//
// parser
//

enum prec {
  None,
  Ass,
  Logical,
  Bitwise,
  Comp,
  Sum,
  Product,
  Logical_n_Bitwise_Not,
  Prefix,
  Member_Acess,
  Ar_Subscripting,
  Fn_Call,
  Postfix,
};

struct Parser {
  const string& src;
  usize cur;
  vector<Token> tokens;

  Parser(vector<Token> tokens, const string& src) : tokens(tokens), src(src), cur(0) {}

  
  //
  // pratt parser
  // 
  
  Expr* parseExpr(u32 rbp = 0);

  // nud is supposed to parse prefix and literals 
  Expr* nud(const Token& t);

  // led is supposed to parse postfix and infix
  Expr* led(const Token& t, Expr* left);

  static inline u32 left_bp(TokenType t);

  inline bool isAtEnd();
  inline Token peek();
  inline Token next();
  inline bool match(TokenType type);
  inline bool check(TokenType type);
  void error(const string& error_msg);
};
