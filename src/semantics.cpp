#include "headers/ast.h"
#include "headers/lexer.h"
#include "headers/sema.h"
#include "headers/parser.h"
#include <vector>
using namespace std;

void SemaCtx::error(Token tok, const string& msg){
  string start = "./" + filename + ":" + to_string(tok.line) + ":" + to_string(tok.col) + ":SEMANTIC_ERR: ";
  cerr << "\033[32m" << start << "\033[0m";
  cerr << "\033[31m" << msg << "\033[0m" << endl;
  usize end = src.find('\n', tok.lineStart);
  string lineContent = src.substr(tok.lineStart, end - tok.lineStart);
  cerr << lineContent << endl;
  fprintf(stderr, "%*s", tok.col - 1, "");
  cerr << "\033[31m^\033[0m" << endl;
  exit(69);
}

unique_ptr<TypeExpr> make_type(TypeKind t, Token tok){
  auto type = make_unique<TypeExpr>();
  type->type = t;
  type->token = tok;
  return type;
}

unique_ptr<TypeExpr> clone_type(const TypeExpr* t) {
    if(!t) return nullptr;
    auto c = make_type(t->type, t->token);
    c->array_len = t->array_len;
    if(t->base) c->base = clone_type(t->base.get());
    return c;
}

string type_to_string(TypeKind k){
  switch (k) {
    case T_I64: return "i64";
    case T_F64: return "f64";
    case T_BOOL: return "bool";
    case T_CHAR: return "char";
    case T_ARRAY: return "array";
    case T_POINTER: return "pointer";
    case T_REF: return "ref";
    case T_STRING: return "string";
    case T_CUSTOM: return "custom";
    case T_NIL: return "nil";
    case T_FN: return "fn";
      default: return "unknown";
  }
  return "";
}

// utility
bool SemaCtx::type_equal(const TypeExpr* a, const TypeExpr* b){
  if(!a || !b) return false;
  if(a->type != b->type) return false;

  switch (a->type) {
    case T_ARRAY:
    case T_POINTER:
    case T_REF:
      return type_equal(a->base.get(), b->base.get());
    case T_FN:
      if(a->is_variadic != b->is_variadic) return false;
      if(a->param_types.size() != b->param_types.size()) return false;
      for(size_t i = 0; i < a->param_types.size(); i++){
        if(!type_equal(a->param_types[i], b->param_types[i])) return false;
      }
      return type_equal(a->ret_type, b->ret_type);

    default:
      return true;
  }
  return true;
}

bool SemaCtx::type_assignable(const TypeExpr* dst, const TypeExpr* src){
  if(type_equal(dst, src)) return true;

  // additional rules can go here, e.g., implicit conversions
  // e.g., i64 -> f64, T_REF vs T_POINTER, etc.

  return false;
}

bool SemaCtx::stmt_returns(Stmt* s) {
    switch(s->kind){
        case S_RETURN: return true;
        case S_BLOCK:
            for(auto& st : s->stmts){
                if(stmt_returns(st.get())) return true;
            }
            return false;
        case S_IF:
            if(s->else_body)
                return stmt_returns(s->body.get()) && stmt_returns(s->else_body.get());
            return false;
        case S_WHILE:
        case S_LOOP:
        case S_EXPR_STMT:
        case S_VAR:
        case S_BREAK:
        case S_CONTINUE:
            return false;
    }
    return false;
}


void SemaCtx::register_builtins(){
  auto add_builtin = [&](const string& name, vector<TypeExpr*> params, TypeExpr* ret, bool is_variadic = false){
    if(!declare_function(interner->intern(name), params, ret, is_variadic)){
      error(ret->token, "builtin redeclared");
    }
  };
  auto nil_type = make_type(T_NIL, Token{}); // dummy token

  auto int_type = make_type(T_I64, Token{});
  auto str_type = make_type(T_STRING, Token{});

  add_builtin("print_i64", {int_type.get()}, nil_type.get());
  add_builtin("println", {}, nil_type.get());
  add_builtin("exit", {int_type.get()}, nil_type.get());
}


void SemaCtx::run_sema(vector<unique_ptr<Decl>>& program, SemaCtx& ctx){
  // ctx.register_builtins();
// PASS 1: collect global symbols
    for(auto& d : program){

        if(d->kind == D_FN || d->kind == D_EXTRN_FN){

            vector<TypeExpr*> param_types;

            for(auto& p : d->params)
                param_types.push_back(p.type.get());

            if(!ctx.declare_function(d->name.as.interned_id, param_types, d->ret_type.get(), d->is_variadic)){
              error(d->token, "Error: function " + (string)ctx.interner->view(d->name.as.interned_id) + "() already declared\n");
            }
        }
    }

    // PASS 2: analyze declarations
    for(auto& d : program){
        ctx.sema_decl(d.get(), ctx);
    }
}


void SemaCtx::sema_decl(Decl* d, SemaCtx& ctx){
  switch (d->kind) {
    case D_EXTRN_FN:
      break;
    case D_FN:{
        enter_scope();
        ctx.current_return_type = d->ret_type.get();

        // declare parameters in function scope
        for(auto& p : d->params){
          if(!declare_variable(p.name.as.interned_id, p.type.get())){
            error(p.name, "Error: parameter " + (string)ctx.interner->view(p.name.as.interned_id) + " redeclared\n");
          }
        }

        // analyze function body
        sema_stmt(d->body.get(), ctx);
        if(ctx.current_return_type->type != T_NIL && !stmt_returns(d->body.get())){
          error(d->token, "not all code paths return a value in non-void function\n");
        }
        ctx.current_return_type = nullptr;
        leave_scope();
        break;
      }
    case D_STRUCT:
        break;
      
   }
}

void SemaCtx::sema_stmt(Stmt* s, SemaCtx& ctx){
  switch (s->kind) {
      case S_EXPR_STMT:
        sema_expr(s->expr.get(), ctx);
        break;

      case S_VAR: {
        TypeExpr* t = s->type.get();
        if(s->expr){
          unique_ptr<TypeExpr> init_type = sema_expr(s->expr.get(), ctx);

          // type assignability check
          if(!type_assignable(t, init_type.get())){
            error(init_type->token, "Error: cannot assign " + type_to_string(init_type->type) + " to " + type_to_string(t->type) + "\n");
          }
        }
        if(!declare_variable(s->name.as.interned_id, t)) {
          error(s->name, "Error: variable " + (string)ctx.interner->view(s->name.as.interned_id) + " already declared\n");
        }
        break;  
      }

      case S_BLOCK:
        enter_scope();
        for(auto& st : s->stmts) sema_stmt(st.get(), ctx);
        leave_scope(); 
        break;


      case S_IF:
        sema_expr(s->expr.get(), ctx);
        sema_stmt(s->body.get(), ctx);
        if(s->else_body) sema_stmt(s->else_body.get(), ctx);
        break;

      case S_WHILE:
      case S_LOOP:
        ctx.loop_depth++;
        if(s->kind == S_WHILE) sema_expr(s->expr.get(), ctx);
        sema_stmt(s->body.get(), ctx);
        ctx.loop_depth--;
        break;

      case S_RETURN:{
          if(!ctx.current_return_type){
            error(s->token, "Error: return outside function");
          }
          if(s->expr){
            unique_ptr<TypeExpr> ret_type = sema_expr(s->expr.get(), ctx);
            if(!type_assignable(ctx.current_return_type, ret_type.get()))
              error(ret_type->token, "Error: return type mismatch\n");
            
          } else {
              if(ctx.current_return_type->type != T_NIL) error(s->token, "non-void function must return a value");
          }
          
          break;
        }

      case S_BREAK:
      case S_CONTINUE:
        if(ctx.loop_depth == 0){
          error(s->token, "Error: break/continue outside loop\n");
        }
      break;
  }
}


unique_ptr<TypeExpr> SemaCtx::sema_expr(Expr* e, SemaCtx& ctx){
  switch (e->tag) {
    case E_INT: return make_type(T_I64, e->token);
    case E_FLOAT: return make_type(T_F64, e->token);
    case E_BOOL: return make_type(T_BOOL, e->token);
    case E_STRING: return make_type(T_STRING, e->token);
    case E_NIL: return make_type(T_NIL, e->token);

    case E_ID:{
        Symbol* sym = ctx.current_scope->lookup(std::get<IdRef>(e->data).id);
        if(!sym){
            error(e->token, "Error: undefined variable " + (string)ctx.interner->view(std::get<IdRef>(e->data).id) + "\n");
        }
        if(sym->kind == SYM_FN){
          auto fn_type = make_unique<TypeExpr>();
          fn_type->type = T_FN;
          fn_type->param_types = sym->param_types;
          fn_type->ret_type = sym->ret_type;
          fn_type->is_variadic = sym->is_variadic;
          return fn_type;
        } else {
          return clone_type(sym->type);
        }
      }

    case E_UNARY:{
        auto& u = std::get<UnaryExpr>(e->data);
        unique_ptr<TypeExpr> rhs_type = sema_expr(u.expr.get(), ctx);
        // maybe check unary op validity
        switch (u.op) {
          case U_NEG: case U_POS:
            if(rhs_type->type != T_I64 && rhs_type->type != T_F64) error(e->token, "Unary + or - requires numeric type\n");
            break;

          case U_NOT:
            if(rhs_type->type != T_BOOL) error(e->token, "Unary ! requires boolean type\n");
            break;

          case U_DEREF:
             if(rhs_type->type != T_POINTER && rhs_type->type != T_REF)
                error(e->token, "Cannot dereference non-pointer");
              if(!rhs_type->base)
                error(e->token, "pointer has no base type\n");
            return std::move(rhs_type->base);

          case U_ADDR:{
            auto& u = std::get<UnaryExpr>(e->data);
            unique_ptr<TypeExpr> base_type = sema_expr(u.expr.get(), ctx);

            // if(!is_lvalue(u.expr.get()))
            //  error(e->token, "Cannot take address of non-lvalue\n");

            auto ref_type = make_type(T_REF, e->token);
            ref_type->base = std::move(base_type);
            return ref_type;
          }       

          case U_INC: case U_DEC:
            if(!is_lvalue(u.expr)) error(e->token, "Cannot increment non-lvalue");
            if(rhs_type->type != T_I64 && rhs_type->type != T_F64)
                error(e->token, "Increment/decrement requires numeric type");
            break;
        }
        return rhs_type;
      }

    case E_BINARY:{
        auto& b = std::get<BinaryExpr>(e->data);
        unique_ptr<TypeExpr> lhs = sema_expr(b.left.get(), ctx);
        unique_ptr<TypeExpr> rhs = sema_expr(b.right.get(), ctx);
        switch (b.op) {
          case B_PLUS: case B_MINUS: case B_MUL: case B_DIV:
            if(lhs->type != T_I64 && lhs->type != T_F64) error(e->token, "Error: operands must be numeric");
            if(!type_assignable(lhs.get(), rhs.get())) error(e->token, "Error: binary operands must have same type");
            return lhs;
          case B_EQEQ: case B_NOTEQ: case B_LT: case B_LE: case B_GT: case B_GE:
            if(!type_assignable(lhs.get(), rhs.get())) error(e->token, "Error: binary operands must have the same type for comparsion");
            return make_type(T_BOOL, e->token);
          case B_AND: case B_OR:
            if(lhs->type != T_BOOL || rhs->type != T_BOOL) error(e->token, "Error: logical operators require boolean operands");
            return make_type(T_BOOL, e->token);

              default: break;
        }        
        return lhs;
      }

    case E_ASSIGN:{
        auto& a = std::get<AssignExpr>(e->data);
        unique_ptr<TypeExpr> lhs_type = sema_expr(a.left.get(), ctx);
        unique_ptr<TypeExpr> rhs_type = sema_expr(a.right.get(), ctx);
        if(!is_lvalue(a.left))
          error(e->token, "left side of assignment must be an lvalue");
        if(!type_assignable(lhs_type.get(), rhs_type.get())){
          error(e->token, "Error: cannot assign " + type_to_string(rhs_type->type) + " to " + type_to_string(lhs_type->type) + "\n");
        }
        return lhs_type;
      }

    case E_CALL:{
        auto& c = std::get<CallExpr>(e->data);
        // u32 id = std::get<u32>(c.callee->data);

        auto callee_type = sema_expr(c.callee.get(), ctx);
        if(callee_type->type != T_FN){
          error(e->token, "Error: not a function\n");
        }        

        if(!callee_type->is_variadic && c.args.size() != callee_type->param_types.size()){
          error(e->token, "Error: wrong number of arguments\n");
        }

        for(size_t i = 0; i < c.args.size() && i < callee_type->param_types.size(); i++){
          unique_ptr<TypeExpr> arg_t = sema_expr(c.args[i].get(), ctx);
          if(!type_assignable(callee_type->param_types[i], arg_t.get())){
            error(c.args[i]->token, "Error: argument type mismatch\n");
          }
        }
        return make_type(callee_type->ret_type->type, callee_type->ret_type->token);
      }

    case E_INDEX: 
    case E_ARRAY_LIT:
    case E_MEMBER:
        break;
      
  }
  return nullptr;
}
