#include "decay.h"

static UnaryOp token_to_unaryop(TokenType op){
  switch (op) {
    case PLUS: return U_POS;
    case MINUS: return U_NEG;
    case NOT: return U_NOT;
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

void Expr::ast_free_expr(Expr* e){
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
      break;
  }
    delete e;    
}

void print_ident(u16 n){
  for(u16 i = 0; i < n; i++) cout << "\t";
}

void Expr::printExpr(Expr* e, interner_id* id, u16 i){
  print_ident(i);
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
