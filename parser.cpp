#include "decay.h"
#include <vector>

 void Parser::error(const string& msg){
   string start = "file.dcy:" + to_string(peek().line) +  ":" + to_string(peek().col) + ":PARSER_ERR: ";
   cerr << "\033[32m" << start << "\033[0m";
   cerr << "\033[31m" << msg << "\033[0m" << endl;
   usize end = src.find('\n', peek().lineStart);
   string lineContent = src.substr(peek().lineStart, end - peek().lineStart);
   cerr << lineContent << endl;
   fprintf(stderr, "%*s", peek().col - 1, "");
   cerr << "\033[31m^\033[0m" << endl;
   exit(69);
 }



u32 Parser::left_bp(TokenType t){
  switch (t) {
    case  PLUSEQ:
    case  MINUSEQ:
    case  MULEQ:
    case  DIVEQ:
    case  MODEQ:
    case  EQ:
      return Ass;

    case  AND:
    case  OR:
      return Logical;

    case  EQEQ:
    case  NOTEQ:
    case  LT:
    case  LE:
    case  GT:
    case  GE:
      return Comp;

    case  PLUS:
    case  MINUS:
      return Sum;

    case  MUL:
    case  POW:
    case  DIV:
    case  MOD:
      return Product;

    case  NOT:
      return Logical_n_Bitwise_Not;

    case  POINTER:
    case  AMPRESAND:
      return Prefix;

    case  DOT:
      return Member_Acess;

    case  OBRK:
      return Ar_Subscripting;
      
    case  OPRN:
      return Fn_Call;

    case  COLON:
    case  DotDotDot:
    case  QUES:
    case  INC:
    case  DEC:
      return Postfix;

    default: return None;    
  }
}

bool Parser::isAtEnd(){
  return cur >= tokens.size() || tokens[cur].type == EoF;
}

Token Parser::peek(){
  return !isAtEnd() ? tokens[cur] : tokens.back();
}

bool Parser::check(TokenType t){
  return peek().type == t;
}

bool Parser::match(TokenType t){
  if(check(t)){
    next();
    return true;
  } else {
    return false;
  }
}

Token Parser::next(){
  return !isAtEnd() ? tokens[cur++] : tokens.back();
}


Expr* Parser::nud(const Token& t){
  switch (t.type) {
    case INT_LIT: { return Expr::make_int_expr(t, t.as.val); }
    case FLOAT_LIT: { return Expr::make_float_expr(t, t.as.fval); }
    case STRING_LIT: { return Expr::make_string_expr(t, t.lexeme); }
    case TRUE: { return Expr::make_bool_expr(t, true); }
    case FALSE: { return Expr::make_bool_expr(t, false); }
    case NILL: { return Expr::make_nil_expr(t); }
    case ID: { return Expr::make_id_expr(t, t.as.interned_id); }
    case OPRN: { Expr* expr = parseExpr(); if(!match(CPRN)){ error("unmatched ')'"); } return expr; }

    case MINUS:
    case PLUS:
    case NOT:
      return Expr::make_unary_expr(t, parseExpr(left_bp(t.type)));

      default: error("unexpected token");
      return nullptr;
  }  
}

Expr* Parser::led(const Token& t, Expr* left){
  switch (t.type) {
    case PLUS:
    case MINUS:
    case MUL:
    case DIV:
    case MOD:
    case EQEQ:
    case NOTEQ:
    case LE:
    case LT:
    case GT:
    case GE:
    case PLUSEQ:
    case MINUSEQ:
    case MULEQ:
    case DIVEQ:
    case MODEQ:
    case OR:
    case AND:
      return Expr::make_binary_expr(left, t, parseExpr(left_bp(t.type)));

    case EQ:
      return Expr::make_assign_expr(left, t, parseExpr(left_bp(t.type) - 1));

    case INC:
    case DEC:
      return Expr::make_unary_expr(t, left);
    
    case OPRN: {
      vector<Expr*>* args = new vector<Expr*>{};
      if(!check(CPRN)){
        do {
          args->push_back(parseExpr());
        } while(match(COMMA));
      }
      if(!match(CPRN)){ error("unmatched ')'"); } 
      return Expr::make_call_expr(left, t, args);
      }

      default: error("unexpected token");
      return left;

  }
}

Expr* Parser::parseExpr(u32 rbp){
  Token t = next();
  Expr* left = nud(t);
  while(!isAtEnd() && rbp < left_bp(peek().type)){
    Token op = next();
    left = led(op, left);
  }
  return left;
}
