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

  auto program = parse.parseProgram();

  for(auto p : program){
    print_decl(p, &id);
  }
  
  for(auto* p : program){
    free_decl(p);
  }
  
  // for (const auto& t : tokens) {
  //   cout << "file.dcy:" << t.line << ":" << t.col
  //        << ", lexeme: \"" << t.lexeme << "\""
  //        << ", token: " << token_name(t.type);

  //   if (t.type == INT_LIT) {
  //     cout << ", value: " << t.as.val;
  //   } else if (t.type == FLOAT_LIT) {
  //     cout << ", value: " << t.as.fval;
  //   } else if (t.type == ID) {
  //     cout << ", interned: " << id.view(t.as.interned_id);
  //   }

  //   cout << '\n';
  // }  

  return 0;
}
