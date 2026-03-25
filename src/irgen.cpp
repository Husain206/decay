#include "headers/irgen.h"
#include "headers/ast.h"
#include "utils/interner.h"
#include "headers/ir.h"
#include "headers/lexer.h"
#include <memory>
#include <string>
#include <vector>
using namespace std;



string IrGen::gen_lvalue(Expr* e) {
  switch(e->tag) {
    case E_ID:
      return static_cast<string>(interner->view(GET_EXPR(IdRef).id));

    case E_INDEX:
    case E_MEMBER:
    break;
    
    default:
      cerr << "not an lvalue\n"; exit(69);
  }
  return "";
}

string IrGen::gen_expr(Expr *e){
  switch (e->tag) {
    case E_INT:
      return to_string(GET_EXPR(i64));

    case E_FLOAT:
      return to_string(GET_EXPR(f64));

    case E_BOOL:
      return to_string(GET_EXPR(bool));

    case E_STRING:{
      auto str_id = GET_EXPR(StrRef).id;
      return static_cast<string>(string_interner->view(str_id));    
    }

    case E_ID:{ 
      string addr = static_cast<string>(interner->view(GET_EXPR(IdRef).id));
      string val = ir->newTemp();
      ir->code.push_back({TACOp::Load, val, addr, ""});
      return val;
    }

    case E_UNARY:{
        auto& u = GET_EXPR(UnaryExpr);

        string val;
        if(u.op == U_INC || u.op == U_DEC){
          string addr = gen_lvalue(u.expr.get());
          string loaded = ir->newTemp();
          ir->code.push_back({TACOp::Load, loaded, addr, ""}); // t = load addr

          string one = "1";
          string res;

          if(u.op == U_INC)
            res = ir->emitBinOp(TACOp::Add, loaded, one); 
          else
            res = ir->emitBinOp(TACOp::Sub, loaded, one);

          ir->emitAssign(addr, res); 

          return val = (u.op == U_INC) ? res : loaded;
        } else {
          val = gen_expr(u.expr.get());
        switch (u.op) {
          case U_NEG:
            return ir->emitBinOp(TACOp::Sub, "", val);
          case U_NOT:
            return ir->emitBinOp(TACOp::Not, "", val);


          default:
             cerr << "unhandled unary op in IR: " << e->tag << "\n";
             exit(69);
        }
      }
      return val;
    }
    
    case E_BINARY:{
      auto& b = GET_EXPR(BinaryExpr);


      if(b.op == B_AND || b.op == B_OR){
        string lhs_val = gen_expr(b.left.get());
        string res = ir->newTemp();
        string endLabel = ir->newLabel();
        string skipLabel = ir->newLabel();

        if(b.op == B_AND){
            // if lhs is false, skip evaluating rhs
            ir->emitJz(lhs_val, skipLabel);
            string rhs_val = gen_expr(b.right.get());
            ir->emitAssign(res, rhs_val);
            ir->emitJmp(endLabel);
            ir->emitLabel(skipLabel);
            ir->emitAssign(res, "0"); 
        } else { // OR
            // if lhs is true, skip evaluating rhs
            ir->emitJnz(lhs_val, skipLabel);
            string rhs_val = gen_expr(b.right.get());
            ir->emitAssign(res, rhs_val);
            ir->emitJmp(endLabel);
            ir->emitLabel(skipLabel);
            ir->emitAssign(res, "1"); 
        }
        ir->emitLabel(endLabel);
        return res;
      }
      string lhs = gen_expr(b.left.get());
      string rhs = gen_expr(b.right.get());

      TACOp op;
      switch (b.op) {
        GEN_BINOP_MATCH(B_PLUS, Add);
        GEN_BINOP_MATCH(B_MINUS, Sub);
        GEN_BINOP_MATCH(B_MUL, Mul);
        GEN_BINOP_MATCH(B_DIV, Div);
        GEN_BINOP_MATCH(B_LT, Lt);
        GEN_BINOP_MATCH(B_GT, Gt);
        GEN_BINOP_MATCH(B_LE, Le);
        GEN_BINOP_MATCH(B_GE, Ge);
        GEN_BINOP_MATCH(B_EQEQ, EqEq);
        GEN_BINOP_MATCH(B_NOTEQ, Ne);
        GEN_BINOP_MATCH(B_MOD, Mod);

          default: abort();
      }
      return ir->emitBinOp(op, lhs, rhs);
    }
    case E_ASSIGN:{
      auto& a = GET_EXPR(AssignExpr);

      string lhs_addr = gen_lvalue(a.left.get()); 
      string rhs = gen_expr(a.right.get());

        switch (e->token.type) {
          case PLUSEQ:{
            string lhs_val = ir->newTemp();
            ir->code.push_back({TACOp::Load, lhs_val, lhs_addr, ""});
            rhs = ir->emitBinOp(TACOp::Add, lhs_val, rhs);
            break;
          }
          case MINUSEQ:{
            string lhs_val = ir->newTemp();
            ir->code.push_back({TACOp::Load, lhs_val, lhs_addr, ""});
            rhs = ir->emitBinOp(TACOp::Sub, lhs_val, rhs);
            break;
          }
          case MULEQ:{
            string lhs_val = ir->newTemp();
            ir->code.push_back({TACOp::Load, lhs_val, lhs_addr, ""});
            rhs = ir->emitBinOp(TACOp::Mul, lhs_val, rhs);
            break;
          }
          case DIVEQ:{
            string lhs_val = ir->newTemp();
            ir->code.push_back({TACOp::Load, lhs_val, lhs_addr, ""});
            rhs = ir->emitBinOp(TACOp::Div, lhs_val, rhs);
            break;
          }
          default:
            break;
        }
      
      ir->emitAssign(lhs_addr, rhs);
      return lhs_addr;  
    }

    case E_CALL:{
      auto& c = GET_EXPR(CallExpr);
      vector<string> args;
      for(auto& a : c.args)
        args.push_back(gen_expr((a.get())));

      string fn;
      if(c.callee->tag == E_ID){
          fn = static_cast<string>(interner->view(std::get<IdRef>(c.callee->data).id));
      } else {
          fn = gen_expr(c.callee.get());
      }
      
      string t = ir->newTemp();
      ir->code.push_back({TACOp::Call, t, fn, "", args});
      return t;   
    }

    default:
      cerr << "unhandled expr in IR: " << e->tag << "\n";
      exit(69);
  }
}


void IrGen::gen_stmt(Stmt* s){
  switch (s->kind) {
    case S_EXPR_STMT:{
        if(s->expr->tag == E_STRING){
          auto str = std::get<StrRef>(s->expr->data).id;
          string val = static_cast<string>(string_interner->view(str));
          ir->code.push_back({TACOp::PrintStr, val, "", ""});
        } else 
            gen_expr(s->expr.get());
      break;
    }

    case S_VAR:{
        string name = static_cast<string>(interner->view(s->name.as.interned_id));
        if(s->expr){
          string val = gen_expr(s->expr.get());
          ir->emitAssign(name, val);
        }
        break;
      }

    case S_BLOCK:
      for(auto& st : s->stmts)
        gen_stmt(st.get());
      break;

    case S_IF:{
        string cond = gen_expr(s->expr.get());

        string elseLabel = ir->newLabel();
        string endLabel = ir->newLabel();

        ir->emitJz(cond, elseLabel);

        gen_stmt(s->body.get());
        ir->emitJmp(endLabel);

        ir->emitLabel(elseLabel);

        if(s->else_body)
          gen_stmt(s->else_body.get());

        ir->emitLabel(endLabel);
        break;
      }

    case S_LOOP:
    case S_WHILE:{
        string start = ir->newLabel();
        string end = ir->newLabel();

        continue_labels.push_back(start);
        break_labels.push_back(end);
        
        ir->emitLabel(start);
        if(s->kind == S_WHILE){
          string cond = gen_expr(s->expr.get());
          ir->emitJz(cond, end);
        }

        gen_stmt(s->body.get());
        ir->emitJmp(start);

        ir->emitLabel(end);

        continue_labels.pop_back();
        break_labels.pop_back();
        break;
      }

    case S_RETURN:{
        if(s->expr){
          string val = gen_expr(s->expr.get());
          ir->code.push_back({TACOp::Return, val, "", ""});
        } else {
          ir->code.push_back({TACOp::Return, "", "", ""});
        }
        break;
      }

    case S_BREAK:
      ir->emitJmp(break_labels.back());
      break;
    
    case S_CONTINUE:
      ir->emitJmp(continue_labels.back());
      break;

    default:
      cerr << "unhandled stmt in IR: " << s->kind << "\n";
      exit(69);

  } 
}

void IrGen::gen_decl(Decl* d){
  if(d->kind == D_FN){
    string fnName = static_cast<string>(interner->view(d->name.as.interned_id));
    vector<string> params;
    for(auto& p : d->params){
      params.push_back(static_cast<string>(interner->view(p.name.as.interned_id)));
    }
    ir->code.push_back({TACOp::FnBegin, fnName, "", "", {}, params});
    gen_stmt(d->body.get());
    ir->code.push_back({TACOp::FnEnd, fnName, "", ""});
  }
}

void IrGen::gen_program(vector<unique_ptr<Decl>>& program){
  for(auto& d : program){
    gen_decl(d.get());
  }
}
