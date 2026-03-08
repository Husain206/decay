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

vector<Decl*> Parser::parseProgram(){
  vector<Decl*> program;

  while(!isAtEnd()){
    program.push_back(parseDecl());
  }
  return program;
}

Decl* Parser::parseDecl(){
  if(check(SUS)) return parseExternalFnDecl();
  if(check(FUCK)) return parseFnDecl();

  error("expected top-level declaration");
  return nullptr;
}

vector<Param> Parser::parseParamsList(bool* is_variadic){
  vector<Param> params;
  *is_variadic = false;

  if(check(CPRN)) return params;
  do {
    if(match(DotDotDot)){
      *is_variadic = true;
      break;
    }

  if(!check(ID)) error("expected parameter name");
  Token name = next();

  CONSUME(COLON, "expected ':' after parameter name");
  TypeExpr* type = parseType();

  params.push_back({name, type});
  if(check(CPRN)) break;

  CONSUME(COMMA, "expected ',' between parameters");
  } while(true);

  return params;
}

Decl* Parser::parseExternalFnDecl(){
  Token tok = next();

  if(!check(ID)) error("expected function name after sus");
  Token name = next();

  CONSUME(OPRN, "expected '(' after function name");

  bool is_variadic = false;
  vector<Param> params = parseParamsList(&is_variadic);
  CONSUME(CPRN, "expected ')' after parameter list");
  CONSUME(COLON, "expected ':' before return type");

  TypeExpr* ret_type = parseType();

  CONSUME(SEMICOLON, "expected ';' after extern declaration");

  return Decl::make_extern_fn_decl(tok, name, std::move(params), ret_type, is_variadic);
}

Decl* Parser::parseFnDecl(){
  Token tok = next();

  if(!check(ID)) error("expected function name after fuck");
  Token name = next();

  CONSUME(OPRN, "expected '(' after function name");

  bool is_variadic = false;
  vector<Param> params = parseParamsList(&is_variadic);

  CONSUME(CPRN, "expected ')' after parameter list");
  CONSUME(COLON, "expected ':' before return type");

  TypeExpr* ret_type = parseType();

  if(!check(OCBRK)) error("expected function body");
  Stmt* body = parseBlock();

  return Decl::make_fn_decl(tok, name, std::move(params), ret_type, body, is_variadic);
}

Stmt* Parser::parseStmt(){
  if(check(OCBRK)) return parseBlock();
  if(check(LET)) return parseVarDecl();
  if(check(IF)) return parseIF();
  if(check(WHILE)) return parseWhile();
  if(check(RETURN)) return parseReturn();
  if(check(BREAK)) return parseBreak();
  if(check(CONTINUE)) return parseContinue();

  return parseExprStmt();
}

Stmt* Parser::parseBlock(){
  Token tok = next();
  vector<Stmt*> stmts;

  while(!isAtEnd() && !check(CCBRK)){
    stmts.push_back(parseStmt());
  }
  CONSUME(CCBRK, "expected '}' to close block");
  return Stmt::make_block_stmt(tok, std::move(stmts));
}

Stmt* Parser::parseVarDecl(){
  Token tok = next();

  if(!check(ID)) error("expected identifier after 'let'");
  Token name = next();
  CONSUME(COLON, "expected ':' after variable name");

  TypeExpr* type = parseType();
  Expr* init = nullptr;
  if(match(EQ)) init = parseExpr();

  CONSUME(SEMICOLON, "expected ';' after varibale declaration");

  return Stmt::make_var_stmt(name, type, init, tok);
}

Stmt* Parser::parseIF(){
  Token tok = next();

  Expr* cond = parseExpr();

  Stmt* then_body = parseStmt();
  Stmt* else_body = nullptr;

  if(match(ELSE)){
    else_body = parseStmt();
  }

  return Stmt::make_if_stmt(tok, cond, then_body, else_body);
}

Stmt* Parser::parseWhile(){
  Token tok = next();
  Expr* cond = parseExpr();

  Stmt* body = parseStmt();

  return Stmt::make_while_stmt(tok, cond, body);
}

Stmt* Parser::parseReturn(){
  Token tok = next();
  Expr* value = nullptr;

  if(!check(SEMICOLON)){
    value = parseExpr();
  }
  CONSUME(SEMICOLON, "expected ';' after return");
  return Stmt::make_return_stmt(tok, value);
}

Stmt* Parser::parseBreak(){
  Token tok = next();
  CONSUME(SEMICOLON, "expected ';' after break");
  return Stmt::make_break_stmt(tok);
}

Stmt* Parser::parseContinue(){
  Token tok = next();
  CONSUME(SEMICOLON, "expected ';' after continue");
  return Stmt::make_continue_stmt(tok);
}

Stmt* Parser::parseExprStmt(){
  Expr* expr = parseExpr();
  CONSUME(SEMICOLON, "expected ';' after expression");
  return Stmt::make_expr_stmt(expr, expr->token);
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
    case INC:
    case DEC:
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

TypeExpr* Parser::make_type(TypeKind t, Token tok){
  TypeExpr* type = new TypeExpr;
  type->type = t;
  type->token = tok;
  return type;
}

TypeExpr* Parser::parseType(){
  if(match(AMPRESAND)){
    Token amp = tokens[cur - 1];
    TypeExpr* base = parseType();
    TypeExpr* ty = make_type(T_POINTER, amp); // maybe T_REF but fine now
    ty->base = base;
    return ty;
  }
  if(match(MUL)){
    Token star = tokens[cur - 1];
    TypeExpr* base = parseType();
    TypeExpr* ty = make_type(T_POINTER, star);
    ty->base = base;
    return ty;
  }
  Token t = next();

  switch (t.type) {
    case I64: return make_type(T_I64, t);
    case F64: return make_type(T_F64, t);
    case STRING: return make_type(T_STRING, t);
    case CHAR: return make_type(T_CHAR, t);
    case TRUE:
    case FALSE:
      error("bool is not a type token yet");
      return nullptr;
    case ID: {
        TypeExpr* ty = make_type(T_CUSTOM, t);
        ty->interner_id = t.as.interned_id;
        return ty;
    }
    default: error("expected type");
    return nullptr;
  }
}
