#pragma once

#include "ast.h"
#include "lexer.h"
#include <memory>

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
  const std::string& src;
  const std::string& filename;
  usize cur;
  std::vector<Token> tokens;
  interner_id* str_interner;
  
  Parser(std::vector<Token> tokens, const std::string& src, const std::string& filename, interner_id* str_interner)
   : tokens(tokens), src(src), cur(0), filename(filename), str_interner(str_interner) {}

  std::vector<std::unique_ptr<Decl>> parseProgram();
  
  //
  // recursive decent parser
  // 

  std::unique_ptr<Decl> parseDecl();
  std::unique_ptr<Decl> parseExternalFnDecl();
  std::unique_ptr<Decl> parseFnDecl();
  std::unique_ptr<Decl> parseStructDecl();
  std::vector<Param> parseParamsList(bool* is_variadic);

  std::unique_ptr<TypeExpr> parseType();
  
  std::unique_ptr<Stmt> parseStmt();
  std::unique_ptr<Stmt> parseExprStmt();
  std::unique_ptr<Stmt> parseVarDecl();
  std::unique_ptr<Stmt> parseBlock();
  std::unique_ptr<Stmt> parseIF();
  std::unique_ptr<Stmt> parseWhile();
  std::unique_ptr<Stmt> parseLoop();
  std::unique_ptr<Stmt> parseReturn();
  std::unique_ptr<Stmt> parseBreak();
  std::unique_ptr<Stmt> parseContinue();
  
  //
  // pratt parser
  // 
  
  std::unique_ptr<Expr> parseExpr(u32 rbp = 0);

  // nud is supposed to parse prefix and literals 
  std::unique_ptr<Expr> nud(const Token& t);

  // led is supposed to parse postfix and infix
  std::unique_ptr<Expr> led(const Token& t, std::unique_ptr<Expr> left);

  std::unique_ptr<Expr> parseInterpolatedString(const Token& t);

  inline bool isAtEnd();
  inline const Token& peek();
  inline Token& next();
  inline bool match(TokenType type);
  inline bool check(TokenType type);
  void error(const std::string& error_msg);
};

inline u32 left_bp(TokenType t);
bool is_lvalue(const std::unique_ptr<Expr>& e);
