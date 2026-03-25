#include "headers/ast.h"
#include "headers/cgen.h"
#include "headers/irgen.h"
#include "headers/decay.h"
#include "utils/interner.h"
#include "headers/ir.h"
#include "headers/lexer.h"
#include "headers/parser.h"
#include "headers/sema.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

enum class Option {
  NONE,
  HELP,
  EMIT_C,
  EXEC_VM,
  PRINT_TOKEN,
  PRINT_AST,
  PRINT_IR
};

void print_help() {
  cout << "Custom Compiler\n";
  cout << "Generates C code and bytecode for a register-based IR/VM.\n\n";
  cout << "Usage:\n";
  cout << "  ./dcy <file.dcy> [option]\n\n";
  cout << "Options:\n";
  cout << "  -h,  --help         Show this help message\n";
  cout << "  -c,  --emit-c       Emit C code to 'out.c'\n";
  cout << "  -v,  --exec-vm      Execute VM bytecode (WIP)\n";
  cout << "  -pt, --print-tokens Print Tokens\n";
  cout << "  -pa, --print-ast    Print AST\n";
  cout << "  -pi, --print-ir     Print IR\n";
}

struct Options {
  bool help = false;
  bool emit_c = false;
  bool exec_vm = false;
  bool print_tokens = false;
  bool print_ast = false;
  bool print_ir = false;
};

Options parse_option(int argc, char* argv[]) {
  Options opts;

  for(int i = 2; i < argc; i++){
    string arg = argv[i];
    if (arg == "-h" || arg == "--help")               opts.help = true;
    else if (arg == "-c" || arg == "--emit-c")        opts.emit_c = true;
    else if (arg == "-v" || arg == "--exec-vm")       opts.exec_vm = true;
    else if (arg == "-pt" || arg == "--print-tokens") opts.print_tokens = true;
    else if (arg == "-pa" || arg == "--print-ast")    opts.print_ast = true;
    else if (arg == "-pi" || arg == "--print-ir")     opts.print_ir = true;
    else {
      cerr << "Error: Unknown option '" << arg << "'\n";
      print_help();
      exit(1);
    }
  }
  return opts;
}

vector<unique_ptr<Decl>> front_end(const string &src, const string &filename,
                                   interner_id &id_intern,
                                   interner_id &str_intern, bool print_tokens,
                                   bool print_ast) {
  Lexer lex(src, id_intern, str_intern, filename);
  auto tokens = lex.tokenize();

  Parser parser(tokens, src, filename, &str_intern);
  auto program = parser.parseProgram();

  if (print_tokens) {
    for (const auto &t : tokens) {
      cout << "file.dcy:" << t.line << ":" << t.col << ",lexeme : \""
           << str_intern.view(t.as.interned_str) << "\""
           << ", token: " << token_name(t.type);
      if (t.type == INT_LIT) {
        cout << ", value: " << t.as.val;
      } else if (t.type == FLOAT_LIT) {
        cout << ", value: " << t.as.fval;
      } else if (t.type == ID) {
        cout << ", interned: " << id_intern.view(t.as.interned_id);
      }
      cout << '\n';
    }
  }

  if (print_ast) {
    for (auto &decl : program) {
      print_decl(decl.get(), &id_intern, &str_intern);
    }
  }

  SemaCtx ctx(src, filename);
  ctx.interner = &id_intern;

  Scope global;
  ctx.current_scope = &global;

  ctx.run_sema(program, ctx);

  cout << "\nSemantic analysis complete\n\n";
  return program;
}

IR back_end(vector<unique_ptr<Decl>> program, interner_id &id_intern,
            interner_id &str_intern, bool print_ir) {
  IR ir;
  IrGen codegen(&id_intern, &str_intern, &ir);
  codegen.gen_program(program);

  if (print_ir) {
    printTAC(ir.code);
  }

  return ir;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    cerr << "Error: No input file provided.\n";
    print_help();
    return 1;
  }

  string filename = argv[1];
  Option option = Option::NONE;

  Options opts = parse_option(argc, argv);
  if(opts.help){
    print_help();
    return 0;    
  }
  
  string src;
  CHECK_RDFILE(filename, src);

  interner_id id_intern{};
  interner_id str_intern{};

  auto program =
      front_end(src, filename, id_intern, str_intern, opts.print_tokens, opts.print_ast);
  IR ir = back_end(std::move(program), id_intern, str_intern, opts.print_ir);

  switch (option) {
  case Option::NONE:
  case Option::EMIT_C:{
    if(!opts.print_ir) printTAC(ir.code);
    cout << "\nemitting C code still not done yet...\n\n";
    break;
  }

  default:
    break;
  }

  return 0;
}
