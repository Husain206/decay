#include "headers/decay.h"
#include "headers/ast.h"

using namespace std;

const char* token_name(TokenType t) {
  switch (t) {
    case SUS: return "SUS";
    case FUCK: return "FUCK";
    case SUCK: return "SUCK";
    case LET: return "LET";
    case RETURN: return "RETURN";
    case I64: return "I64";
    case F64: return "F64";
    case CHAR: return "CHAR";
    case IF: return "IF";
    case ELSE: return "ELSE";
    case WHILE: return "WHILE";
    case TRUE: return "TRUE";
    case FALSE: return "FALSE";
    case STRING: return "STRING";
    case BOOL: return "BOOL";
    case NILL: return "NILL";
    case LOOP: return "LOOP";
    case CONTINUE: return "CONTINUE";
    case BREAK: return "BREAK";
    case ID: return "ID";
    case OPRN: return "OPRN";
    case CPRN: return "CPRN";
    case OCBRK: return "OCBRK";
    case CCBRK: return "CCBRK";
    case OBRK: return "OBRK";
    case CBRK: return "CBRK";
    case COLON: return "COLON";
    case SEMICOLON: return "SEMICOLON";
    case COMMA: return "COMMA";
    case POINTER: return "POINTER";
    case AMPRESAND: return "AMPRESAND";
    case DotDotDot: return "DotDotDot";
    case STRING_LIT: return "STRING_LIT";
    case INT_LIT: return "INT_LIT";
    case FLOAT_LIT: return "FLOAT_LIT";
    case DOT: return "DOT";
    case QUES: return "QUES";
    case BITWISE_RIGHT_SHIFT: return "BITWISE_RIGHT_SHIFT";
    case BITWISE_LEFT_SHIFT: return "BITWISE_LEFT_SHIFT";
    case BITWISE_OR: return "BITWISE_OR";
    case PLUS: return "PLUS";
    case MINUS: return "MINUS";
    case MUL: return "MUL";
    case DIV: return "DIV";
    case MOD: return "MOD";
    case EQ: return "EQ";
    case EQEQ: return "EQEQ";
    case NOTEQ: return "NOTEQ";
    case LT: return "LT";
    case LE: return "LE";
    case GT: return "GT";
    case GE: return "GE";
    case INC: return "INC";
    case DEC: return "DEC";
    case PLUSEQ: return "PLUSEQ";
    case MINUSEQ: return "MINUSEQ";
    case MULEQ: return "MULEQ";
    case DIVEQ: return "DIVEQ";
    case MODEQ: return "MODEQ";
    case AND: return "AND";
    case OR: return "OR";
    case NOT: return "NOT";
    case ILLEGAL: return "ILLEGAL";
    case EoF: return "EoF";
  }
  return "UNKNOWN";
}


void print_indent(u16 n){
  for(u16 i = 0; i < n; i++) std::cout << "   ";
}

void printExpr(const Expr* e, interner_id* id, interner_id* string_id, int indent) {
    print_indent(indent);
    switch(e->tag) {
        case E_INT:
            std::cout << "I64(" << std::get<int64_t>(e->data) << ")\n"; break;
        case E_FLOAT:
            std::cout << "F64(" << std::get<double>(e->data) << ")\n"; break;
        case E_BOOL:
            std::cout << "BOOL(" << (std::get<bool>(e->data) ? "true" : "false") << ")\n"; break;
        case E_STRING:
            std::cout << "STRING(" << string_id->view(std::get<StrRef>(e->data).id) << ")\n"; break;
        case E_NIL:
            std::cout << "NIL()\n"; break;
        case E_ID:
            std::cout << "ID(" << id->view(std::get<IdRef>(e->data).id) << ")\n"; break;

        case E_UNARY: {
            const auto& u = std::get<UnaryExpr>(e->data);
            std::cout << "UNARY_OP(" << static_cast<int>(u.op) << ")\n";
            printExpr(u.expr.get(), id, string_id, indent+1);
            break;
        }

        case E_BINARY: {
            const auto& b = std::get<BinaryExpr>(e->data);
            std::cout << "BIN_OP(" << static_cast<int>(b.op) << ")\n";
            printExpr(b.left.get(), id, string_id, indent+1);
            printExpr(b.right.get(), id, string_id, indent+1);
            break;
        }

        case E_ASSIGN: {
            const auto& a = std::get<AssignExpr>(e->data);
            std::cout << "ASSIGN\n";
            printExpr(a.left.get(), id, string_id,indent+1);
            printExpr(a.right.get(), id, string_id, indent+1);
            break;
        }

        case E_CALL: {
            const auto& c = std::get<CallExpr>(e->data);
            std::cout << "CALL\n";
            printExpr(c.callee.get(), id, string_id, indent+1);
            print_indent(indent+1); std::cout << "ARGS\n";
            for(const auto& arg : c.args) printExpr(arg.get(), id, string_id, indent+2);
            break;
        }

        case E_INDEX: {
            const auto& ix = std::get<IndexExpr>(e->data);
            std::cout << "INDEX\n";
            printExpr(ix.base.get(), id, string_id,indent+1);
            printExpr(ix.index.get(), id, string_id, indent+1);
            break;
        }

        case E_ARRAY_LIT: {
            const auto& arr = std::get<ArrayLitExpr>(e->data);
            std::cout << "ARRAY_LIT\n";
            for(const auto& elem : arr.elems) printExpr(elem.get(), id, string_id, indent+1);
            break;
        }

        case E_MEMBER: {
            const auto& m = std::get<MemberExpr>(e->data);
            std::cout << "MEMBER(" << id->view(m.member_id) << ")\n";
            printExpr(m.base.get(), id, string_id, indent+1);
            break;
        }
    }
}
void print_type(TypeExpr* t, interner_id* id){
  if(!t){
    std::cout << "<null-type>";
    return;
  }

  switch(t->type){
    case T_I64: std::cout << "i64"; break;
    case T_F64: std::cout << "f64"; break;
    case T_STRING: std::cout << "string"; break;
    case T_CHAR: std::cout << "char"; break;
    case T_BOOL: std::cout << "bool"; break;
    case T_NIL: std::cout << "nil"; break;
    case T_POINTER:
      std::cout << "*";
      print_type(t->base.get(), id);
      break;
    case T_REF:
      std::cout << "&";
      print_type(t->base.get(), id);
      break;
    case T_ARRAY:
      if(t->array_len < 0) std::cout << "[]";
      else std::cout << "[" << t->array_len << "]";
      print_type(t->base.get(), id);
      break;
    case T_CUSTOM:
      std::cout << id->view(t->interner_id);
      break;
    case T_FN:
      break;
  }
}

void print_stmt(Stmt* s, interner_id* id, interner_id* string_id, u16 depth){
  print_indent(depth);

  switch(s->kind){
    case S_EXPR_STMT:
      std::cout << "EXPR_STMT\n";
      printExpr(s->expr.get(), id, string_id, depth + 1);
      break;

    case S_VAR:
      std::cout << "VAR_DECL(" << id->view(s->name.as.interned_id) << ": ";
      print_type(s->type.get(), id);
      std::cout << ")\n";
      if(s->expr) printExpr(s->expr.get(), id, string_id, depth + 1);
      break;

    case S_BLOCK:
      std::cout << "BLOCK\n";
      for(auto& st : s->stmts) print_stmt(st.get(), id, string_id, depth + 1);
      break;

    case S_IF:
      std::cout << "IF\n";
      print_indent(depth + 1); std::cout << "COND\n";
      printExpr(s->expr.get(), id, string_id, depth + 2);
      print_indent(depth + 1); std::cout << "THEN\n";
      print_stmt(s->body.get(), id, string_id, depth + 2);
      if(s->else_body){
        print_indent(depth + 1); std::cout << "ELSE\n";
        print_stmt(s->else_body.get(), id, string_id, depth + 2);
      }
      break;

    case S_WHILE:
      std::cout << "WHILE\n";
      print_indent(depth + 1); std::cout << "COND\n";
      printExpr(s->expr.get(), id, string_id, depth + 2);
      print_indent(depth + 1); std::cout << "BODY\n";
      print_stmt(s->body.get(), id, string_id, depth + 2);
      break;

    case S_LOOP:
      std::cout << "LOOP\n";
      print_indent(depth + 1); std::cout << "BODY\n";
      print_stmt(s->body.get(), id, string_id, depth + 2);
      break;

    case S_RETURN:
      std::cout << "RETURN\n";
      if(s->expr) printExpr(s->expr.get(), id, string_id, depth + 1);
      break;

    case S_BREAK:
      std::cout << "BREAK\n";
      break;

    case S_CONTINUE:
      std::cout << "CONTINUE\n";
      break;
  }
}

void print_decl(Decl* d, interner_id* id, interner_id* string_id, u16 depth){
  print_indent(depth);

  switch(d->kind){
    case D_EXTRN_FN:
      std::cout << "EXTERN_FN(" << id->view(d->name.as.interned_id) << ")\n";
      print_indent(depth + 1); std::cout << "PARAMS\n";
      for(auto& p : d->params){
        print_indent(depth + 2);
        std::cout << id->view(p.name.as.interned_id) << ": ";
        print_type(p.type.get(), id);
        std::cout << "\n";
      }
      if(d->is_variadic){
        print_indent(depth + 2);
        std::cout << "...\n";
      }
      print_indent(depth + 1); std::cout << "RET ";
      print_type(d->ret_type.get(), id);
      std::cout << "\n";
      break;

    case D_FN:
      std::cout << "FN(" << id->view(d->name.as.interned_id) << ")\n";
      print_indent(depth + 1); std::cout << "PARAMS\n";
      for(auto& p : d->params){
        print_indent(depth + 2);
        std::cout << id->view(p.name.as.interned_id) << ": ";
        print_type(p.type.get(), id);
        std::cout << "\n";
      }
      if(d->is_variadic){
        print_indent(depth + 2);
        std::cout << "...\n";
      }
      print_indent(depth + 1); std::cout << "RET ";
      print_type(d->ret_type.get(), id);
      std::cout << "\n";
      print_indent(depth + 1); std::cout << "BODY\n";
      print_stmt(d->body.get(), id, string_id, depth + 2);
      break;

    case D_STRUCT:
      cout << "STRUCT(" << id->view(d->name.as.interned_id) << ")\n";
        for(auto& [tok, type] : d->fields){
          print_indent(depth + 1);
          cout << id->view(tok.as.interned_id) << "(";
          print_type(type.get(), id);
          cout << ")\n";
        }
  }
}


string opToStr(TACOp op) {
    switch(op) {
        case TACOp::Add: return "+";
        case TACOp::Sub: return "-";
        case TACOp::Mul: return "*";
        case TACOp::Div: return "/";
        case TACOp::Lt: return "<";
        case TACOp::Le: return "<=";
        case TACOp::Gt: return ">";
        case TACOp::Ge: return ">=";
        case TACOp::EqEq: return "==";
        case TACOp::Ne: return "!=";
        case TACOp::Jz: return "jz";
        case TACOp::Jnz: return "jnz";
        case TACOp::Jmp: return "jmp";
        case TACOp::Label: return "label";
        case TACOp::Assign: return "=";
        case TACOp::Return: return "return";
        case TACOp::Not: return "!";
        case TACOp::Mod: return "%";
        case TACOp::And: return "&&";
        case TACOp::Or: return "||";
        default: return "?";
    }
}

void printTAC(const std::vector<TAC> &code) {
    for (auto &inst : code) {
        switch(inst.op) {
            case TACOp::Label:
                std::cout << inst.dest << ":\n";
                break;

            case TACOp::Assign:
                std::cout << inst.dest << " = " << inst.arg1 << "\n";
                break;

            case TACOp::Store:
                std::cout << "store " << inst.dest << ", " << inst.arg1 << "\n";
                break;

            case TACOp::Load:
                std::cout << inst.dest << " = load " << inst.arg1 << "\n";
                break;

            case TACOp::Jz:
            case TACOp::Jnz:
                std::cout << opToStr(inst.op) << " " << inst.arg1 << " " << inst.dest << "\n";
                break;

            case TACOp::Jmp:
                std::cout << "jmp " << inst.dest << "\n";
                break;

            case TACOp::Return:
                std::cout << "return " << (!inst.dest.empty() ? inst.dest : "") << "\n";
                break;

            case TACOp::Call:
                std::cout << inst.dest << " = call " << inst.arg1 << "(";
                for (size_t i = 0; i < inst.args.size(); i++) {
                    std::cout << inst.args[i];
                    if (i + 1 < inst.args.size()) std::cout << ", ";
                }
                std::cout << ")\n";
                break;

            case TACOp::FnBegin:
                std::cout << "function " << inst.dest << " begin\n";
                if(inst.params.empty()) break;
                cout << "params [";
                for (size_t i = 0; i < inst.params.size(); i++) {
                    std::cout << inst.params[i];
                    if (i + 1 < inst.params.size()) std::cout << ", ";
                }
                std::cout << "]\n";
                break;

            case TACOp::FnEnd:
                std::cout << "function " << inst.dest << " end\n";
                break;

            default:
                // fallback for binary/unary ops
                std::cout << inst.dest << " = " << inst.arg1 
                          << " " << opToStr(inst.op) 
                          << " " << inst.arg2 << "\n";
                break;
        }
    }
}

