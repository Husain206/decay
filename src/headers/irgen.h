#pragma once

#include "ast.h"
#include "../utils/interner.h"
#include <memory>
#include <string>
#include <vector>
#include "ir.h"
#include "sema.h"

#define GET_EXPR(type) std::get<type>(e->data)
#define GEN_BINOP_MATCH(ExprType, TACType) case ExprType: op = TACOp::TACType; break;


struct IrGen {
  interner_id* interner;
  interner_id* string_interner;
  IR* ir;

  IrGen(interner_id* interner, interner_id* string_interner, IR* ir) : interner(interner), string_interner(string_interner), ir(ir) {} 

  std::vector<std::string> break_labels;
  std::vector<std::string> continue_labels;
  
  std::string gen_expr(Expr* e);
  std::string gen_lvalue(Expr* e);
  void gen_stmt(Stmt* s);
  void gen_decl(Decl* d);
  void gen_program(std::vector<std::unique_ptr<Decl>>& program);
};
