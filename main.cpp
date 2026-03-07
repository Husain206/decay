#include "decay.h"


int main(int argc, char* argv[]){

  if(argc < 2){
    cerr << "usage: ./dcy <file.dcy>\n";
    return 1;
  }

  string src;
  string filename = argv[argc - 1];
  CHECK_RDFILE(filename, src);
      
  interner_id id{};
  Lexer lex(src, id);
  auto tokens = lex.tokenize();

  Parser parse(tokens, src);

  Expr* expr = parse.parseExpr();
  expr->printExpr(expr, &id);
  expr->ast_free_expr(expr);


  
  
  for (const auto& t : tokens) {
    cout << "file.dcy:" << t.line << ":" << t.col
         << ", lexeme: \"" << t.lexeme << "\""
         << ", token: " << token_name(t.type);

    if (t.type == INT_LIT) {
      cout << ", value: " << t.as.val;
    } else if (t.type == FLOAT_LIT) {
      cout << ", value: " << t.as.fval;
    } else if (t.type == ID) {
      cout << ", interned: " << id.view(t.as.interned_id);
    }

    cout << '\n';
  }  

  return 0;
}
