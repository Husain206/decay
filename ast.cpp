#include "decay.h"

static UnaryOp token_to_unaryop(TokenType op){
  switch (op) {
    case PLUS: return U_POS;
    case MINUS: return U_NEG;
    case NOT: return U_NOT;
    case INC: return U_INC;
    case DEC: return U_DEC;
      default: return U_POS;
  }
}

static BinaryOp token_to_binaryop(TokenType op){
  switch (op) {
    case PLUS: return B_PLUS;
    case MINUS: return B_MINUS;
    case MUL: return B_MUL;
    case DIV: return B_DIV;
    case MOD: return B_MOD;
    case EQEQ: return B_EQEQ;
    case NOTEQ: return B_NOTEQ;
    case LT: return B_LT;
    case LE: return B_LE;
    case GT: return B_GT;
    case GE: return B_GE;
    case PLUSEQ: return B_PLUSEQ;
    case MINUSEQ: return B_MINUSEQ;
    case MULEQ: return B_MULEQ;
    case DIVEQ: return B_DIVEQ;
    case MODEQ: return B_MODEQ;
    case OR: return B_OR;
    case AND: return B_AND;

      default: return B_PLUS;
  }
}

Expr* Expr::make_expr(ExprKind kind, Token tok){
  Expr* expr = new Expr;
  expr->tag = kind;
  expr->token = tok;
  return expr;
}

Expr* Expr::make_int_expr(Token tok, int64_t v){
  MAKE_EXPR(E_INT, tok);
  expr->as.int_val = v;
  return expr;
}

Expr* Expr::make_float_expr(Token tok, double v){
  MAKE_EXPR(E_FLOAT, tok);
  expr->as.float_val = v; 
  return expr;
}

Expr* Expr::make_bool_expr(Token tok, bool v){
  MAKE_EXPR(E_BOOL, tok);
  expr->as.bool_val = v;
  return expr;
}

Expr* Expr::make_id_expr(Token tok, uint32_t id){
  MAKE_EXPR(E_ID, tok);
  expr->as.interned_id = id;
  return expr;
}

Expr* Expr::make_string_expr(Token tok, string str){
  MAKE_EXPR(E_STRING, tok);
  expr->lexeme = str;
  return expr;
}

Expr* Expr::make_unary_expr(Token op, Expr *lhs){
  MAKE_EXPR(E_UNARY, op);
  expr->as.unary.op = token_to_unaryop(op.type);
  expr->as.unary.expr = lhs;
  return expr;
}

Expr* Expr::make_binary_expr(Expr *lhs, Token op, Expr *rhs){
  MAKE_EXPR(E_BINARY, op);
  expr->as.binary.left = lhs;
  expr->as.binary.op = token_to_binaryop(op.type);
  expr->as.binary.right = rhs;
  return expr;
}

Expr* Expr::make_assign_expr(Expr *lhs, Token op, Expr *rhs){
  MAKE_EXPR(E_ASSIGN, op);
  expr->as.assign.left = lhs;
  expr->as.assign.right = rhs;
  return expr;
}

Expr* Expr::make_call_expr(Expr *callee, Token tok, vector<Expr *>* args){
  MAKE_EXPR(E_CALL, tok);
  expr->as.call.callee = callee;
  expr->as.call.args = args;
  return expr;
}

Expr* Expr::make_nil_expr(Token tok){
  MAKE_EXPR(E_NIL, tok);
  return expr;
}


Stmt* Stmt::make_stmt(StmtKind kind, Token tok){
  Stmt* s = new Stmt;
  s->kind = kind;
  s->token = tok;
  return s;
}

Stmt* Stmt::make_expr_stmt(Expr *expr, Token tok){
  MAKE_STMT(S_EXPR_STMT, tok);
  s->expr = expr;
  return s;
}

Stmt* Stmt::make_block_stmt(Token tok, vector<Stmt *> stmts){
  MAKE_STMT(S_BLOCK, tok);
  s->stmts = std::move(stmts);
  return s;  
}

Stmt* Stmt::make_var_stmt(Token name, TypeExpr *type, Expr *init, Token tok){
  MAKE_STMT(S_VAR, tok);
  s->name = name;
  s->type = type;
  s->expr = init;
  return s;
}

Stmt* Stmt::make_if_stmt(Token tok, Expr *cond, Stmt *then_body, Stmt *else_body){
  MAKE_STMT(S_IF, tok);
  s->expr = cond;
  s->body = then_body;
  s->else_body = else_body;
  return s;
}


Stmt* Stmt::make_while_stmt(Token tok, Expr *cond, Stmt *body){
  MAKE_STMT(S_WHILE, tok);
  s->expr = cond;
  s->body = body;
  return s;
}

Stmt* Stmt::make_return_stmt(Token tok, Expr *expr){
  MAKE_STMT(S_RETURN, tok);
  s->expr = expr;
  return s;
}

Stmt* Stmt::make_break_stmt(Token tok){
  MAKE_STMT(S_BREAK, tok);
  return s;
}

Stmt* Stmt::make_continue_stmt(Token tok){
  MAKE_STMT(S_CONTINUE, tok);
  return s;
}


Decl* Decl::make_decl(DeclKind kind, Token tok){
  Decl* d = new Decl;
  d->kind = kind;
  d->token = tok;
  return d;
}

Decl* Decl::make_fn_decl(Token tok, Token name, vector<Param> params, TypeExpr *ret_type, Stmt *body, bool is_variadic){
  MAKE_DECL(D_FN, tok);
  d->name = name;
  d->params = std::move(params);
  d->ret_type = ret_type;
  d->body = body;
  d->is_variadic = is_variadic;
  return d;
}

Decl* Decl::make_extern_fn_decl(Token tok, Token name, vector<Param> params, TypeExpr *ret_type, bool is_variadic){
  MAKE_DECL(D_EXTRN_FN, tok);
  d->name = name;
  d->params = std::move(params);
  d->ret_type = ret_type;
  d->body = nullptr;
  d->is_variadic = is_variadic;
  return d;
}
