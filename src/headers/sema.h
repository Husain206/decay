#pragma once

#include "ast.h"
#include "../utils/util.h"
#include <memory>
#include <unordered_map>

// SEMANTIC ANALYSIS
//  SYMBOL TABLE

// scope building -> identifier resolution -> basic type checking -> control-flow validation

enum SymbolKind {
  SYM_VAR,
  SYM_FN,
  SYM_STRUCT,
};

struct Symbol {
  SymbolKind kind = SYM_VAR;

  // for vars
  TypeExpr* type = nullptr;

  // for funca
  std::vector<TypeExpr*> param_types;
  TypeExpr* ret_type = nullptr;
  bool is_variadic = false;
};

struct Scope {
  std::unordered_map<u32, Symbol> symbols;
  Scope* parent = nullptr;

  Symbol* lookup(u32 name);
  bool insert(u32 name, Symbol sym);
};

struct Type {
  enum { I64, F64, BOOL, CHAR, NIL, POINTER, REF, FN, CUSTOM } kind;
  Type* base = nullptr;
};


struct SemaCtx {
  const std::string& src;
  const std::string& filename;
  SemaCtx(const std::string& src, const std::string& filename) : src(src), filename(filename) {}
  
  Scope* current_scope = nullptr;
  TypeExpr* current_return_type = nullptr;
  int loop_depth = 0;
  interner_id* interner = nullptr;

  
  void enter_scope();
  void leave_scope();
  bool declare_variable(u32 name, TypeExpr* type);
  bool declare_function(u32 name, std::vector<TypeExpr*>& params, TypeExpr* ret_type, bool variadic);  

  void register_builtins();

  void run_sema(std::vector<std::unique_ptr<Decl>>& program, SemaCtx& ctx);
  void sema_decl(Decl* d, SemaCtx& ctx);
  void sema_stmt(Stmt* s, SemaCtx& ctx);
  std::unique_ptr<TypeExpr> sema_expr(Expr* e, SemaCtx& ctx);
  bool type_equal(const TypeExpr* a, const TypeExpr* b);
  bool type_assignable(const TypeExpr* dst, const TypeExpr* src);
  bool stmt_returns(Stmt* s);

  void error(Token tok, const std::string& msg);
};

std::unique_ptr<TypeExpr> make_type(TypeKind t, Token tok);
std::unique_ptr<TypeExpr> clone_type(const TypeExpr* t);
