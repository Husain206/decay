#include "headers/parser.h"
#include "headers/lexer.h"
#include "headers/sema.h"

using namespace std;

 void Parser::error(const string& msg){
   Token t = peek();
   string start = "./" + filename + ":" + to_string(t.line) +  ":" + to_string(t.col) + ":PARSER_ERR: ";
   cerr << "\033[32m" << start << "\033[0m";
   cerr << "\033[31m" << msg << "\033[0m" << endl;
   usize end = src.find('\n', t.lineStart);
   string lineContent = src.substr(t.lineStart, end - t.lineStart);
   cerr << lineContent << endl;
   fprintf(stderr, "%*s", t.col - 1, "");
   cerr << "\033[31m^\033[0m" << endl;
   exit(69);
 }

  bool is_lvalue(const std::unique_ptr<Expr>& e){
    if(!e) return false;
    return e->tag == E_ID || e->tag == E_INDEX || e->tag == E_MEMBER ||
    (e->tag == E_UNARY && std::get<UnaryExpr>(e->data).op == U_DEREF);
  }


u32 left_bp(TokenType t){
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

const Token& Parser::peek(){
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

Token& Parser::next(){
  return !isAtEnd() ? tokens[cur++] : tokens.back();
}

vector<unique_ptr<Decl>> Parser::parseProgram(){
  vector<unique_ptr<Decl>> program;

  while(!isAtEnd()){
    program.push_back(parseDecl());
  }
  return program;
}

  unique_ptr<Decl> Parser::parseDecl(){
  if(check(SUS)) return parseExternalFnDecl();
  if(check(FUCK)) return parseFnDecl();
  if(check(SUCK)) return parseStructDecl();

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
  unique_ptr<TypeExpr> type = parseType();

  params.push_back({name, std::move(type)});
  if(check(CPRN)) break;

  CONSUME(COMMA, "expected ',' between parameters");
  } while(true);

  return params;
}

unique_ptr<Decl> Parser::parseExternalFnDecl(){
  Token tok = next();

  if(!check(ID)) error("expected function name after sus");
  Token name = next();

  CONSUME(OPRN, "expected '(' after function name");

  bool is_variadic = false;
  vector<Param> params = parseParamsList(&is_variadic);
  CONSUME(CPRN, "expected ')' after parameter list");
  CONSUME(COLON, "expected ':' before return type");

  unique_ptr<TypeExpr> ret_type = parseType();

  CONSUME(SEMICOLON, "expected ';' after extern declaration");

  return make_extern_fn_decl(tok, name, std::move(params), std::move(ret_type), is_variadic);
}

unique_ptr<Decl> Parser::parseFnDecl(){
  Token tok = next();

  if(!check(ID)) error("expected function name after fuck");
  Token name = next();

  CONSUME(OPRN, "expected '(' after function name");

  bool is_variadic = false;
  vector<Param> params = parseParamsList(&is_variadic);

  CONSUME(CPRN, "expected ')' after parameter list");
  CONSUME(COLON, "expected ':' before return type");

  unique_ptr<TypeExpr> ret_type = parseType();

  if(!check(OCBRK)) error("expected function body");
  unique_ptr<Stmt> body = parseBlock();

  return make_fn_decl(tok, name, std::move(params), std::move(ret_type), std::move(body), is_variadic);
}

unique_ptr<Decl> Parser::parseStructDecl(){
    Token tok = next(); 

    if(!check(ID)) error("expected struct name after suck");
    Token name = next();

    CONSUME(OCBRK, "expected '{'");

    vector<pair<Token, unique_ptr<TypeExpr>>> fields;

    while(!check(CCBRK)){
        Token field = next();
        CONSUME(COLON, "expected ':'");
        auto type = parseType();
        CONSUME(SEMICOLON, "expected ';'");
        fields.push_back({field, std::move(type)});
    }

    CONSUME(CCBRK, "expected '}'");

    return make_struct_decl(tok, name, std::move(fields));
}

unique_ptr<Stmt> Parser::parseStmt(){
  if(check(OCBRK)) return parseBlock();
  if(check(LET)) return parseVarDecl();
  if(check(IF)) return parseIF();
  if(check(WHILE)) return parseWhile();
  if(check(LOOP)) return parseLoop();
  if(check(RETURN)) return parseReturn();
  if(check(BREAK)) return parseBreak();
  if(check(CONTINUE)) return parseContinue();

  return parseExprStmt();
}

unique_ptr<Stmt> Parser::parseBlock(){
  Token tok = next();
  vector<unique_ptr<Stmt>> stmts;

  while(!isAtEnd() && !check(CCBRK)){
    stmts.push_back(parseStmt());
  }
  CONSUME(CCBRK, "expected '}' to close block");
  return make_block_stmt(tok, std::move(stmts));
}

unique_ptr<Stmt> Parser::parseVarDecl(){
  Token tok = next();

  if(!check(ID)) error("expected identifier after 'let'");
  Token name = next();
  CONSUME(COLON, "expected ':' after variable name");

  unique_ptr<TypeExpr> type = parseType();
  unique_ptr<Expr> init = nullptr;
  if(match(EQ)) init = parseExpr();

  CONSUME(SEMICOLON, "expected ';' after variable declaration");

  return make_var_stmt(name, std::move(type), std::move(init), tok);
}

unique_ptr<Stmt> Parser::parseIF(){
  Token tok = next();

  unique_ptr<Expr> cond = parseExpr();

  unique_ptr<Stmt> then_body = parseStmt();
  unique_ptr<Stmt> else_body = nullptr;

  if(match(ELSE)){
    else_body = parseStmt();
  }

  return make_if_stmt(tok, std::move(cond), std::move(then_body), std::move(else_body));
}

unique_ptr<Stmt> Parser::parseWhile(){
  Token tok = next();
  auto cond = parseExpr();

  unique_ptr<Stmt> body = parseStmt();

  return make_while_stmt(tok, std::move(cond), std::move(body));
}

unique_ptr<Stmt> Parser::parseLoop(){
  Token tok = next();
  unique_ptr<Stmt> body = parseStmt();

  return make_loop_stmt(tok, std::move(body));
}


unique_ptr<Stmt> Parser::parseReturn(){
  Token tok = next();
  unique_ptr<Expr> value = nullptr;

  if(!check(SEMICOLON)){
    value = parseExpr();
  }
  CONSUME(SEMICOLON, "expected ';' after return");
  return make_return_stmt(tok, std::move(value));
}

unique_ptr<Stmt> Parser::parseBreak(){
  Token tok = next();
  CONSUME(SEMICOLON, "expected ';' after break");
  return make_break_stmt(tok);
}

unique_ptr<Stmt> Parser::parseContinue(){
  Token tok = next();
  CONSUME(SEMICOLON, "expected ';' after continue");
  return make_continue_stmt(tok);
}

unique_ptr<Stmt> Parser::parseExprStmt(){
  unique_ptr<Expr> expr = parseExpr();
  Token tok = expr->token;
  CONSUME(SEMICOLON, "expected ';' after expression");
  return make_expr_stmt(std::move(expr), tok);
}

unique_ptr<Expr> Parser::nud(const Token& t){
  switch (t.type) {
    case INT_LIT: { return make_int_expr(t, t.as.val); }
    case FLOAT_LIT: { return make_float_expr(t, t.as.fval); }
    case STRING_LIT: { return make_string_expr(t, t.as.interned_str); }
    case TRUE: { return make_bool_expr(t, true); }
    case FALSE: { return make_bool_expr(t, false); }
    case NILL: { return make_nil_expr(t); }
    case ID: { return make_id_expr(t, t.as.interned_id); }
    case OPRN: { auto expr = parseExpr(); if(!match(CPRN)){ error("unmatched ')'"); } return expr; }

    case MINUS:
    case PLUS:
    case NOT:
    case INC:
    case DEC:
      return make_unary_expr(t, parseExpr(left_bp(t.type)));

    
    case AMPRESAND:
    case MUL:{
      auto rhs = parseExpr(left_bp(t.type));
      if(!is_lvalue(rhs)) error("cannot do deref/ref operations on an rvalue");
      return make_unary_expr(t, std::move(rhs));
    }
    case OBRK:{
      vector<unique_ptr<Expr>> elems;
      if(!check(CBRK)){
        do {
          elems.push_back(parseExpr());
        } while(match(COMMA));
      }
      CONSUME(CBRK, "expected ']' after array literal");
      return make_array_lit_expr(t, std::move(elems));
    }

      default: error("unexpected token");
      return nullptr;
  }  
}

unique_ptr<Expr> Parser::led(const Token& t, unique_ptr<Expr> left){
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
    case OR:
    case AND:
      return make_binary_expr(std::move(left), t, parseExpr(left_bp(t.type)));

    case PLUSEQ:
    case MINUSEQ:
    case MULEQ:
    case DIVEQ:
    case MODEQ:
    case EQ:
      if(!is_lvalue(left)) error("cannot assign an rvalue to an lvalue");
      return make_assign_expr(std::move(left), t, parseExpr(left_bp(t.type) - 1));

    case INC:
    case DEC:
      if(!is_lvalue(left)) error("cannot increment an rvalue");
      return make_unary_expr(t, std::move(left));
    
    case OPRN: {
      vector<unique_ptr<Expr>> args;
      if(!check(CPRN)){
        do {
          args.push_back(parseExpr());
        } while(match(COMMA));
      }
      if(!match(CPRN)){ error("unmatched ')'"); } 
      return make_call_expr(std::move(left), t, std::move(args));
      }

    case OBRK:{
      auto idx = parseExpr();
      CONSUME(CBRK, "unmatched '[': expected ']' after index expression");
      return make_index_expr(std::move(left), t, std::move(idx));
    }

    case DOT:{
        if(!check(ID)) error("expected member name after '.'");
        Token member = next();
        return make_member_expr(std::move(left), member);
      }

      default: error("unexpected token");
      return left;

  }
}

unique_ptr<Expr> Parser::parseExpr(u32 rbp){
  Token t = next();
  auto left = nud(t);
  while(!isAtEnd() && rbp < left_bp(peek().type)){
    Token op = next();
    left = led(op, std::move(left));
  }
  return left;
}

unique_ptr<TypeExpr> Parser::parseType(){
  if(match(AMPRESAND)){
    Token amp = tokens[cur - 1];
    unique_ptr<TypeExpr> base = parseType();
    unique_ptr<TypeExpr> ty = make_type(T_REF, amp); 
    ty->base = std::move(base);
    return ty;
  }
  if(match(MUL)){
    Token star = tokens[cur - 1];
    unique_ptr<TypeExpr> base = parseType();
    unique_ptr<TypeExpr> ty = make_type(T_POINTER, star);
    ty->base = std::move(base);
    return ty;
  }

  if(match(OBRK)){
    Token lb = tokens[cur - 1];
    i64 len = -1;

    if(!check(CBRK)){
      auto len_expr = parseExpr();

      if(len_expr->tag != E_INT){
        error("array size must be an integer literal");
      }

      len = std::get<i64>(len_expr->data);
    }

    CONSUME(CBRK, "expected ']' after '[' in array type");
    unique_ptr<TypeExpr> base = parseType();
    unique_ptr<TypeExpr> ty = make_type(T_ARRAY, lb);
    ty->base = std::move(base);
    ty->array_len = len;
    return ty;
  }
  
  Token t = next();

  switch (t.type) {
    case I64: return make_type(T_I64, t);
    case F64: return make_type(T_F64, t);
    case STRING: return make_type(T_STRING, t);
    case CHAR: return make_type(T_CHAR, t);
    case BOOL: return make_type(T_BOOL, t);
    case ID: {
        unique_ptr<TypeExpr> ty = make_type(T_CUSTOM, t);
        ty->interner_id = t.as.interned_id;
        return ty;
    }
    default: error("expected type");
    return nullptr;
  }
}
