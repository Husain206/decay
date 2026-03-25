#include "headers/ast.h"

using namespace std;

static UnaryOp token_to_unaryop(TokenType op){
  switch (op) {
    case PLUS: return U_POS;
    case MINUS: return U_NEG;
    case NOT: return U_NOT;
    case INC: return U_INC;
    case DEC: return U_DEC;
    case AMPRESAND: return U_ADDR;
    case MUL: return U_DEREF;
      default: cerr << "invalid unary operator\n"; abort();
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
      default: cerr << "invalid binary operator\n"; abort();

  }
}

unique_ptr<Expr> make_expr(ExprKind kind, Token tok){
  unique_ptr<Expr> expr = make_unique<Expr>();
  expr->tag = kind;
  expr->token = tok;
  return expr;
}

unique_ptr<Expr> make_int_expr(Token tok, int64_t v){
  MAKE_EXPR(E_INT, tok);
  expr->data = v;
  return expr;
}

unique_ptr<Expr> make_float_expr(Token tok, double v){
  MAKE_EXPR(E_FLOAT, tok);
  expr->data = v; 
  return expr;
}

unique_ptr<Expr> make_bool_expr(Token tok, bool v){
  MAKE_EXPR(E_BOOL, tok);
  expr->data = v;
  return expr;
}

unique_ptr<Expr> make_id_expr(Token tok, u32 id){
  MAKE_EXPR(E_ID, tok);
  expr->data = IdRef{id};
  return expr;
}

unique_ptr<Expr> make_string_expr(Token tok, u32 str_id){
  MAKE_EXPR(E_STRING, tok);
  expr->data = StrRef{str_id};
  return expr;
}

unique_ptr<Expr> make_unary_expr(Token op, unique_ptr<Expr> lhs){
  MAKE_EXPR(E_UNARY, op);
  expr->data = UnaryExpr{token_to_unaryop(op.type), std::move(lhs)};
  return expr;
}

unique_ptr<Expr> make_binary_expr(unique_ptr<Expr> lhs, Token op, unique_ptr<Expr> rhs){
  MAKE_EXPR(E_BINARY, op);
  expr->data = BinaryExpr{std::move(lhs), token_to_binaryop(op.type), std::move(rhs)};
  return expr;
}

unique_ptr<Expr> make_assign_expr(unique_ptr<Expr> lhs, Token op, unique_ptr<Expr> rhs){
  MAKE_EXPR(E_ASSIGN, op);
  expr->data = AssignExpr{std::move(lhs), std::move(rhs)};
  return expr;
}

unique_ptr<Expr> make_call_expr(unique_ptr<Expr> callee, Token tok, vector<unique_ptr<Expr>> args){
  MAKE_EXPR(E_CALL, tok);
  expr->data = CallExpr{std::move(callee), std::move(args)};
  return expr;
}

unique_ptr<Expr> make_index_expr(unique_ptr<Expr> base, Token tok, unique_ptr<Expr> index){
  MAKE_EXPR(E_INDEX, tok);
  expr->data = IndexExpr{std::move(base), std::move(index)};
  return expr;
}

unique_ptr<Expr> make_array_lit_expr(Token tok, vector<unique_ptr<Expr>> elems){
  MAKE_EXPR(E_ARRAY_LIT, tok);
  expr->data = ArrayLitExpr{std::move(elems)};
  return expr;
}

unique_ptr<Expr> make_member_expr(unique_ptr<Expr> base, Token member_tok){
  MAKE_EXPR(E_MEMBER, member_tok);
  expr->data = MemberExpr{std::move(base), member_tok.as.interned_id};
  return expr;
}

unique_ptr<Expr> make_nil_expr(Token tok){
  MAKE_EXPR(E_NIL, tok);
  return expr;
}


unique_ptr<Stmt> make_stmt(StmtKind kind, Token tok){
  unique_ptr<Stmt> s = make_unique<Stmt>();
  s->kind = kind;
  s->token = tok;
  return s;
}

unique_ptr<Stmt> make_expr_stmt(unique_ptr<Expr> expr, Token tok){
  MAKE_STMT(S_EXPR_STMT, tok);
  s->expr = std::move(expr);
  return s;
}

unique_ptr<Stmt> make_block_stmt(Token tok, vector<unique_ptr<Stmt>> stmts){
  MAKE_STMT(S_BLOCK, tok);
  s->stmts = std::move(stmts);
  return s;  
}

unique_ptr<Stmt> make_var_stmt(Token name, unique_ptr<TypeExpr> type, unique_ptr<Expr> init, Token tok){
  MAKE_STMT(S_VAR, tok);
  s->name = name;
  s->type = std::move(type);
  s->expr = std::move(init);
  return s;
}

unique_ptr<Stmt> make_if_stmt(Token tok, unique_ptr<Expr> cond, unique_ptr<Stmt> then_body, unique_ptr<Stmt> else_body){
  MAKE_STMT(S_IF, tok);
  s->expr = std::move(cond);
  s->body = std::move(then_body);
  s->else_body = std::move(else_body);
  return s;
}


unique_ptr<Stmt> make_while_stmt(Token tok, unique_ptr<Expr> cond, unique_ptr<Stmt> body){
  MAKE_STMT(S_WHILE, tok);
  s->expr = std::move(cond);
  s->body = std::move(body);
  return s;
}

 unique_ptr<Stmt> make_loop_stmt(Token tok, unique_ptr<Stmt> body){
   MAKE_STMT(S_LOOP, tok);
   s->body = std::move(body);
   return s;
 }

unique_ptr<Stmt> make_return_stmt(Token tok, unique_ptr<Expr> expr){
  MAKE_STMT(S_RETURN, tok);
  s->expr = std::move(expr);
  return s;
}

unique_ptr<Stmt> make_break_stmt(Token tok){
  MAKE_STMT(S_BREAK, tok);
  return s;
}

unique_ptr<Stmt> make_continue_stmt(Token tok){
  MAKE_STMT(S_CONTINUE, tok);
  return s;
}


unique_ptr<Decl> make_decl(DeclKind kind, Token tok){
  unique_ptr<Decl> d = make_unique<Decl>();
  d->kind = kind;
  d->token = tok;
  return d;
}

unique_ptr<Decl> make_fn_decl(Token tok, Token name, vector<Param> params, unique_ptr<TypeExpr> ret_type, unique_ptr<Stmt> body, bool is_variadic){
  MAKE_DECL(D_FN, tok);
  d->name = name;
  d->params = std::move(params);
  d->ret_type = std::move(ret_type);
  d->body = std::move(body);
  d->is_variadic = is_variadic;
  return d;
}

unique_ptr<Decl> make_extern_fn_decl(Token tok, Token name, vector<Param> params, unique_ptr<TypeExpr> ret_type, bool is_variadic){
  MAKE_DECL(D_EXTRN_FN, tok);
  d->name = name;
  d->params = std::move(params);
  d->ret_type = std::move(ret_type);
  d->body = nullptr;
  d->is_variadic = is_variadic;
  return d;
}

std::unique_ptr<Decl> make_struct_decl(Token tok, Token name, std::vector<std::pair<Token, std::unique_ptr<TypeExpr>>> fields){
  MAKE_DECL(D_STRUCT, tok);
  d->name = name;
  d->fields = std::move(fields);
  return d;
}
