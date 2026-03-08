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
    case LET: return "LET";
    case RETURN: return "RETURN";
    case I64: return "I64";
    case F64: return "F64";
    case CHAR: return "CHAR";
    case IF: return "IF";
    case ELSE: return "ELSE";
    case WHILE: return "WHILE";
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
  B_OR,
  B_AND,
};

enum UnaryOp {
  U_NEG,
  U_NOT,
  U_POS,
  U_INC,
  U_DEC,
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


#define MAKE_STMT(stmtkind, token) Stmt* s = make_stmt(stmtkind, token)


enum StmtKind {
  S_EXPR_STMT,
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

  Token name; // for var decl
  TypeExpr* type{nullptr};
  
  Expr* expr{nullptr};
  Expr* expr2{nullptr};
  
  Stmt* body{nullptr};
  Stmt* else_body{nullptr};
  vector<Stmt*> stmts{};

  static Stmt* make_stmt(StmtKind kind, Token tok);
  static Stmt* make_expr_stmt(Expr* expr, Token tok);
  static Stmt* make_block_stmt(Token tok, vector<Stmt*> stmts);
  static Stmt* make_var_stmt(Token name, TypeExpr* type, Expr* init, Token tok);
  static Stmt* make_if_stmt(Token tok, Expr* cond, Stmt* then_body, Stmt* else_body);
  static Stmt* make_while_stmt(Token tok, Expr* cond, Stmt* body);
  static Stmt* make_return_stmt(Token tok, Expr* expr);
  static Stmt* make_break_stmt(Token tok);
  static Stmt* make_continue_stmt(Token tok);
};


#define MAKE_DECL(declkind, token) Decl* d = make_decl(declkind, token) 


enum DeclKind {
  D_EXTRN_FN,
  D_FN,
};

struct Param {
  Token name;
  TypeExpr* type;
};

struct Decl {
  DeclKind kind;
  Token token;
  Token name;
  vector<Param> params{};
  TypeExpr* ret_type{nullptr};
  bool is_variadic{false};
  Stmt* body{nullptr};

  static Decl* make_decl(DeclKind kind, Token tok);
  static Decl* make_extern_fn_decl(Token tok, Token name, vector<Param> params, TypeExpr* ret_type, bool is_variadic);
  static Decl* make_fn_decl(Token tok, Token name, vector<Param> params, TypeExpr* ret_type, Stmt* body, bool is_variadic);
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

#define CONSUME(tokentype, msg)  if(!match(tokentype)) error(msg);

struct Parser {
  const string& src;
  usize cur;
  vector<Token> tokens;

  Parser(vector<Token> tokens, const string& src) : tokens(tokens), src(src), cur(0) {}

  vector<Decl*> parseProgram();
  
  //
  // recursive decent parser
  // 

  Decl* parseDecl();
  Decl* parseExternalFnDecl();
  Decl* parseFnDecl();
  vector<Param> parseParamsList(bool* is_variadic);
  
  TypeExpr* make_type(TypeKind t, Token tok);
  TypeExpr* parseType();

  Stmt* parseStmt();
  Stmt* parseExprStmt();
  Stmt* parseVarDecl();
  Stmt* parseBlock();
  Stmt* parseIF();
  Stmt* parseWhile();
  Stmt* parseReturn();
  Stmt* parseBreak();
  Stmt* parseContinue();
  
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




//
// AST pretty printing
// 

static void print_indent(u16 n){
  for(u16 i = 0; i < n; i++) cout << "   ";
}

static void printExpr(Expr* e, interner_id* id, u16 i){
  print_indent(i);
  switch (e->tag) {
      case E_INT: cout << "I64(" << e->as.int_val << ")\n"; break;
      case E_FLOAT: cout << "F64(" << e->as.float_val << ")\n"; break;
      case E_STRING: cout << "STRING(" << e->lexeme << ")\n"; break;
      case E_BOOL: cout << "BOOL(" << (e->as.bool_val ? "true" : "false") << ")\n"; break;
      case E_NIL: cout << "NIL(" << ")\n"; break;
      case E_ID: cout << "ID(" << id->view(e->as.interned_id) << ")\n"; break;
      case E_UNARY: cout << "UNARY_OP(" << e->as.unary.op << ")\n";
        printExpr(e->as.unary.expr, id, i + 1);
        break;
      case E_BINARY: cout << "BIN_OP(" << e->as.binary.op << ")\n";
        printExpr(e->as.binary.left, id, i + 1);
        printExpr(e->as.binary.right, id, i + 1);
        break;
      case E_ASSIGN: cout << "ASSIGN\n";
        printExpr(e->as.assign.left, id, i + 1);
        printExpr(e->as.assign.right, id, i + 1);
        break;
      case E_CALL: cout << "CALL\n";
        printExpr(e->as.call.callee, id, i + 1);
        for(auto* arg : *e->as.call.args) printExpr(arg, id, i + 1);
        break;
  }  
}

static void print_type(TypeExpr* t, interner_id* id){
  if(!t){
    cout << "<null-type>";
    return;
  }

  switch(t->type){
    case T_I64: cout << "i64"; break;
    case T_F64: cout << "f64"; break;
    case T_STRING: cout << "string"; break;
    case T_CHAR: cout << "char"; break;
    case T_BOOL: cout << "bool"; break;
    case T_NIL: cout << "nil"; break;
    case T_POINTER:
      cout << "*";
      print_type(t->base, id);
      break;
    case T_ARRAY:
      cout << "[]";
      print_type(t->base, id);
      break;
    case T_CUSTOM:
      cout << id->view(t->interner_id);
      break;
  }
}

static void print_stmt(Stmt* s, interner_id* id, u16 depth = 0){
  print_indent(depth);

  switch(s->kind){
    case S_EXPR_STMT:
      cout << "EXPR_STMT\n";
      printExpr(s->expr, id, depth + 1);
      break;

    case S_VAR:
      cout << "VAR_DECL(" << id->view(s->name.as.interned_id) << ": ";
      print_type(s->type, id);
      cout << ")\n";
      if(s->expr) printExpr(s->expr, id, depth + 1);
      break;

    case S_BLOCK:
      cout << "BLOCK\n";
      for(auto* st : s->stmts) print_stmt(st, id, depth + 1);
      break;

    case S_IF:
      cout << "IF\n";
      print_indent(depth + 1); cout << "COND\n";
      printExpr(s->expr, id, depth + 2);
      print_indent(depth + 1); cout << "THEN\n";
      print_stmt(s->body, id, depth + 2);
      if(s->else_body){
        print_indent(depth + 1); cout << "ELSE\n";
        print_stmt(s->else_body, id, depth + 2);
      }
      break;

    case S_WHILE:
      cout << "WHILE\n";
      print_indent(depth + 1); cout << "COND\n";
      printExpr(s->expr, id, depth + 2);
      print_indent(depth + 1); cout << "BODY\n";
      print_stmt(s->body, id, depth + 2);
      break;

    case S_RETURN:
      cout << "RETURN\n";
      if(s->expr) printExpr(s->expr, id, depth + 1);
      break;

    case S_BREAK:
      cout << "BREAK\n";
      break;

    case S_CONTINUE:
      cout << "CONTINUE\n";
      break;

    case S_LOOP:
      cout << "LOOP\n";
      break;
  }
}

static void print_decl(Decl* d, interner_id* id, u16 depth = 0){
  print_indent(depth);

  switch(d->kind){
    case D_EXTRN_FN:
      cout << "EXTERN_FN(" << id->view(d->name.as.interned_id) << ")\n";
      print_indent(depth + 1); cout << "PARAMS\n";
      for(auto& p : d->params){
        print_indent(depth + 2);
        cout << id->view(p.name.as.interned_id) << ": ";
        print_type(p.type, id);
        cout << "\n";
      }
      if(d->is_variadic){
        print_indent(depth + 2);
        cout << "...\n";
      }
      print_indent(depth + 1); cout << "RET ";
      print_type(d->ret_type, id);
      cout << "\n";
      break;

    case D_FN:
      cout << "FN(" << id->view(d->name.as.interned_id) << ")\n";
      print_indent(depth + 1); cout << "PARAMS\n";
      for(auto& p : d->params){
        print_indent(depth + 2);
        cout << id->view(p.name.as.interned_id) << ": ";
        print_type(p.type, id);
        cout << "\n";
      }
      if(d->is_variadic){
        print_indent(depth + 2);
        cout << "...\n";
      }
      print_indent(depth + 1); cout << "RET ";
      print_type(d->ret_type, id);
      cout << "\n";
      print_indent(depth + 1); cout << "BODY\n";
      print_stmt(d->body, id, depth + 2);
      break;
  }
}


//
//  freing memory of ast
//

static void ast_free_expr(Expr* e){
  if(!e) return;

  switch (e->tag) {
    case E_INT:
    case E_FLOAT:
    case E_BOOL:
    case E_ID:
    case E_STRING:
    case E_NIL: break;

    case E_UNARY:
      ast_free_expr(e->as.unary.expr);
      break;

    case E_BINARY:
      ast_free_expr(e->as.binary.left);
      ast_free_expr(e->as.binary.right);
      break;

    case E_ASSIGN:
      ast_free_expr(e->as.assign.left);
      ast_free_expr(e->as.assign.right);
      break;

    case E_CALL:
      ast_free_expr(e->as.call.callee);
      for(const auto& a : *e->as.call.args) ast_free_expr(a);
      delete e->as.call.args;
      break;
  }
    delete e;    
}

static void free_type(TypeExpr* t){
  if(!t) return;
  free_type(t->base);
  delete t;
}

static void free_stmt(Stmt* s){
  if(!s) return;

  free_type(s->type);

  switch(s->kind){
    case S_EXPR_STMT:
      if(s->expr) ast_free_expr(s->expr);
      break;

    case S_VAR:
      if(s->expr) ast_free_expr(s->expr);
      break;

    case S_BLOCK:
      for(auto* st : s->stmts) free_stmt(st);
      break;

    case S_IF:
      if(s->expr) ast_free_expr(s->expr);
      free_stmt(s->body);
      free_stmt(s->else_body);
      break;

    case S_WHILE:
      if(s->expr) ast_free_expr(s->expr);
      free_stmt(s->body);
      break;

    case S_RETURN:
      if(s->expr) ast_free_expr(s->expr);
      break;

    case S_BREAK:
    case S_CONTINUE:
    case S_LOOP:
      break;
  }

  delete s;
}

static void free_decl(Decl* d){
  if(!d) return;

  for(auto& p : d->params){
    free_type(p.type);
  }

  free_type(d->ret_type);
  free_stmt(d->body);

  delete d;
}
