#pragma once

#include "ast.h"
#include "../utils/interner.h"
#include "ir.h"

const char* token_name(TokenType t);
 
void print_indent(u16 n);
void printExpr(const Expr* e, interner_id* id, interner_id* string_id, int indent = 0);
void print_type(TypeExpr* t, interner_id* id);
void print_stmt(Stmt* s, interner_id* id, interner_id* string_id, u16 depth = 0);
void print_decl(Decl* d, interner_id* id, interner_id* string_id, u16 depth = 0);

std::string opToStr(TACOp op);
void printTAC(const std::vector<TAC> &code);
