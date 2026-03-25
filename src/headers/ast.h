#pragma once

#include "lexer.h"
#include <cstdint>
#include <utility>
#include <variant>
#include <memory>
#include <vector>

//
// AST
//
 
#define MAKE_EXPR(exprkind, token) auto expr = make_expr(exprkind, token)
#define MAKE_STMT(stmtkind, token) auto s = make_stmt(stmtkind, token)
#define MAKE_DECL(declkind, token) auto d = make_decl(declkind, token) 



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
  E_INDEX,
  E_ARRAY_LIT,
  E_MEMBER,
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
  U_DEREF,
  U_ADDR,
};

  struct Expr;

  struct IdRef;
  struct StrRef;
  struct UnaryExpr;
  struct BinaryExpr;
  struct AssignExpr;
  struct CallExpr;
  struct IndexExpr;
  struct ArrayLitExpr;
  struct MemberExpr;


  using ExprData = std::variant<
    i64, f64, bool, IdRef, StrRef,
    UnaryExpr, BinaryExpr, AssignExpr, CallExpr, IndexExpr,
    ArrayLitExpr, MemberExpr 
  >;

  struct IdRef {
    u32 id;
  };

  struct StrRef {
    u32 id;
  };
  
  struct UnaryExpr {
      UnaryOp op;
      std::unique_ptr<Expr> expr;
  };

  struct BinaryExpr {
      std::unique_ptr<Expr> left;
      BinaryOp op;
      std::unique_ptr<Expr> right;
  };
  
  struct AssignExpr {
      std::unique_ptr<Expr> left;
      std::unique_ptr<Expr> right;
  };
  
  struct CallExpr {
      std::unique_ptr<Expr> callee;
      std::vector<std::unique_ptr<Expr>> args;
  };
  
  struct IndexExpr {
      std::unique_ptr<Expr> base;
      std::unique_ptr<Expr> index;
  };
  
  struct ArrayLitExpr {
      std::vector<std::unique_ptr<Expr>> elems;
  };
  
  struct MemberExpr {
      std::unique_ptr<Expr> base;
      u32 member_id;
      u32 struct_id;
  };


struct Expr {
  ExprKind tag;
  Token token;
  ExprData data;  
};

std::unique_ptr<Expr> make_expr(ExprKind kind, Token tok);
std::unique_ptr<Expr> make_int_expr(Token tok, i64 v);
std::unique_ptr<Expr> make_float_expr(Token tok, f64 v);
std::unique_ptr<Expr> make_bool_expr(Token tok, bool v);
std::unique_ptr<Expr> make_id_expr(Token tok, u32 id);
std::unique_ptr<Expr> make_string_expr(Token tok, u32 str_id);
std::unique_ptr<Expr> make_unary_expr(Token op, std::unique_ptr<Expr> rhs);
std::unique_ptr<Expr> make_binary_expr(std::unique_ptr<Expr> lhs, Token op, std::unique_ptr<Expr> rhs);
std::unique_ptr<Expr> make_assign_expr(std::unique_ptr<Expr> left, Token op, std::unique_ptr<Expr> rhs);
std::unique_ptr<Expr> make_call_expr(std::unique_ptr<Expr> callee, Token tok, std::vector<std::unique_ptr<Expr>> args);
std::unique_ptr<Expr> make_index_expr(std::unique_ptr<Expr> base, Token tok, std::unique_ptr<Expr> index);
std::unique_ptr<Expr> make_array_lit_expr(Token tok, std::vector<std::unique_ptr<Expr>> elems);
std::unique_ptr<Expr> make_member_expr(std::unique_ptr<Expr> base, Token member_tok);
std::unique_ptr<Expr> make_nil_expr(Token tok);


enum TypeKind {
  T_I64,
  T_F64,
  T_STRING,
  T_CHAR,
  T_BOOL,
  T_NIL,
  T_POINTER,
  T_REF,
  T_ARRAY,
  T_CUSTOM,
  T_FN,
};

struct TypeExpr {
  TypeKind type;
  Token token;
  
  std::unique_ptr<TypeExpr> base = nullptr; // for pointers/arrays
  u32 interner_id = 0; // for custom types
  i64 array_len = -1;

  // for function types
  std::vector<TypeExpr*> param_types;
  TypeExpr* ret_type = nullptr;
  bool is_variadic = false;
};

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
  std::unique_ptr<TypeExpr> type{nullptr};
  
  std::unique_ptr<Expr> expr{nullptr};
  std::unique_ptr<Expr> expr2{nullptr};
  
  std::unique_ptr<Stmt> body{nullptr};
  std::unique_ptr<Stmt> else_body{nullptr};
  std::vector<std::unique_ptr<Stmt>> stmts{};
};

std::unique_ptr<Stmt> make_stmt(StmtKind kind, Token tok);
std::unique_ptr<Stmt> make_expr_stmt(std::unique_ptr<Expr> expr, Token tok);
std::unique_ptr<Stmt> make_block_stmt(Token tok, std::vector<std::unique_ptr<Stmt>> stmts);
std::unique_ptr<Stmt> make_var_stmt(Token name, std::unique_ptr<TypeExpr> type, std::unique_ptr<Expr> init, Token tok);
std::unique_ptr<Stmt> make_if_stmt(Token tok, std::unique_ptr<Expr> cond, std::unique_ptr<Stmt> then_body, std::unique_ptr<Stmt> else_body);
std::unique_ptr<Stmt> make_while_stmt(Token tok, std::unique_ptr<Expr> cond, std::unique_ptr<Stmt> body);
std::unique_ptr<Stmt> make_loop_stmt(Token tok, std::unique_ptr<Stmt> body);
std::unique_ptr<Stmt> make_return_stmt(Token tok, std::unique_ptr<Expr> expr);
std::unique_ptr<Stmt> make_break_stmt(Token tok);
std::unique_ptr<Stmt> make_continue_stmt(Token tok);


enum DeclKind {
  D_EXTRN_FN,
  D_FN,
  D_STRUCT,
};

struct Param {
  Token name;
  std::unique_ptr<TypeExpr> type;
};

struct Decl {
  DeclKind kind;
  Token token;
  Token name;
  std::vector<Param> params{};
  std::unique_ptr<TypeExpr> ret_type{nullptr};
  bool is_variadic{false};
  std::unique_ptr<Stmt> body{nullptr};
  std::vector<std::pair<Token, std::unique_ptr<TypeExpr>>> fields;
};

std::unique_ptr<Decl> make_decl(DeclKind kind, Token tok);
std::unique_ptr<Decl> make_extern_fn_decl(Token tok, Token name, std::vector<Param> params, std::unique_ptr<TypeExpr> ret_type, bool is_variadic);
std::unique_ptr<Decl> make_fn_decl(Token tok, Token name, std::vector<Param> params, std::unique_ptr<TypeExpr> ret_type, std::unique_ptr<Stmt> body, bool is_variadic);
std::unique_ptr<Decl> make_struct_decl(Token tok, Token name, std::vector<std::pair<Token, std::unique_ptr<TypeExpr>>> fields);
