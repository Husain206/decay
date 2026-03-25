#include "headers/lexer.h"
#include <cctype>
using namespace std;

void Lexer::error(const string& msg){
  string start = "./" + filename + ":" + to_string(line) +  ":" + to_string(col) + ":LEXER_ERROR: ";
  cerr << "\033[32m" << start << "\033[0m";
  cerr << "\033[31m" << msg << "\033[0m" << endl;

  usize end = src.find('\n', lineStart);
  string lineContent = src.substr(lineStart, end - lineStart);

  cerr << lineContent << endl;
  fprintf(stderr, "%*s", col - 1, "");

  cerr << "\033[31m^\033[0m" << endl;
  
  exit(69);
}

bool Lexer::isAtEnd(){
  return offset >= src.size();
}

char Lexer::peek(){
  return !isAtEnd() ? src[offset] : '\0'; 
}

char Lexer::peekNext(){
  return offset + 1 < src.size() ? src[offset+1] : '\0';
}

char Lexer::advance(){
  return !isAtEnd() ? src[offset++] : '\0';
}

bool Lexer::match(char c){
  if(peek() == c){
    next();
    return true;
  }
  return false;
}

char Lexer::next(){
  if(isAtEnd()) return '\0';
  char c = advance();
  if(c == '\n'){
    line++;
    col = 1;
    lineStart = offset;
  } else col++;
  return c;  
}

void Lexer::skipWhiteSpace(){
  while(!isAtEnd()){
    if(((peek() == '/' && peekNext() == '/')) || peek() == '#'){
      while(!isAtEnd() && peek() != '\n') next();
    } else if(isspace(peek())) next();
    else break;
  }
}

Token Lexer::number(){
  string num;
  Token n;
  n.col = col;
  n.line = line;
  n.lineStart = lineStart;

  while(true){
    if(isdigit(peek())){
      num += next();
    } else if(!n.num_is_float && peek() == '.'){
      n.num_is_float = true;
      num += next();
    } else {
      break;
    }
  }

  if(n.num_is_float){
 n.as.fval = stod(num);
 n.type = FLOAT_LIT;
  } else {
    n.as.val = stoll(num);
    n.type = INT_LIT;
  }
  return n;
}

//     val = val * 10 - (next() - '0');
//   if(peek() == '.'){
//     n.num_is_float = true;
//     string num;
//   } else 


Token Lexer::str(){
  string str;
  u32 l = line;
  u32 c = col;
  u32 lstrt = lineStart;

  if(next() == '\"'){
    while(peek() != '\"' && !isAtEnd() && peek() != '\n'){
      if(peek() == '\\'){
      next();
        switch (next()) {
          case 'n': str += '\n'; break;
          case 't': str += '\t'; break;
          case 'r': str += '\r'; break;
          case '\\': str += '\\';break;
          case '\"': str += '\"';break;
          case '\'': str += '\'';break;
            default: error("unknown escape sequence");
        }
      } else
      str += next();
    }
    if(peek() != '\"') error("unmatched '\"'"); 
    next();
  }

  u32 interned_str = intern_string->intern(str);
  Token t;
  t.type = STRING_LIT;
  t.line = l;
  t.col = c;
  t.lineStart = lstrt;
  t.as.interned_str = interned_str;
  return t;
}

Token Lexer::keyword(string id, u32 line, u32 col, u32 lineStart){
static const unordered_map<string, TokenType> keywords {
   {"i64", I64},
   {"f64", F64},
   {"sus", SUS},
   {"fuck", FUCK},
   {"suck", SUCK},
   {"let", LET},
   {"return", RETURN},
   {"char", CHAR},
   {"string", STRING},
   {"bool", BOOL},
   {"if", IF},
   {"else", ELSE},
   {"while", WHILE},
   {"true", TRUE},
   {"false", FALSE},
   {"nill", NILL},
   {"loop", LOOP},
   {"continue", CONTINUE},
   {"break", BREAK},
 };

  auto it = keywords.find(id);
  if(it != keywords.end()){
    return {it->second, line, col, lineStart};
  }

  u32 interned_id = interner->intern(id);
  Token t;
  t.type = ID;
  t.line = line;
  t.col = col;
  t.lineStart = lineStart;
  t.as.interned_id = interned_id;
  return t;
}

Token Lexer::identifier(){
  string id;
  u32 l = line;
  u32 c = col;
  // u32 start = offset;

  while(isalnum(peek()) || peek() == '_') id += next();
  
  // string_view id(src.data() + start, offset - start);

  return keyword(id, l, c, lineStart);
}

Token Lexer::symbols(){
  u32 l = line;
  u32 c = col;
  u32 lstrt = lineStart;
  char chr = next();

  Token t;
  t.line = l;
  t.col = c;
  t.lineStart = lstrt;

  switch (chr) {
    // MATCH_2_RETURN_SYMBOLS('+', '=', INC, PLUSEQ, PLUS, "++", "+=", "+");
     case '+': MATCH_2_RETURN_SYMBOLS('+', '=', INC, PLUSEQ, PLUS, "++", "+=", "+");
     case '-': MATCH_2_RETURN_SYMBOLS('-', '=', DEC, MINUSEQ, MINUS, "--", "-=", "-");
     case '*': MATCH_1_RETURN_SYMBOLS('=', MULEQ, MUL, "*=", "*");
     case '/': MATCH_1_RETURN_SYMBOLS('=', DIVEQ, DIV, "/=", "/");
     case ',': RETURN_SYMBOLS(COMMA, ",");
     case '.': MATCH_DOTDOTDOT_SYMBOL('.', DotDotDot, DOT, "...", ".");
     case ';': RETURN_SYMBOLS(SEMICOLON, ";");
     case '{': RETURN_SYMBOLS(OCBRK, "{");
     case '}': RETURN_SYMBOLS(CCBRK, "}");
     case '(': RETURN_SYMBOLS(OPRN, "(");
     case ')': RETURN_SYMBOLS(CPRN, ")");
     case '[': RETURN_SYMBOLS(OBRK, "[");
     case ']': RETURN_SYMBOLS(CBRK, "]");
     case '=': MATCH_1_RETURN_SYMBOLS('=', EQEQ, EQ, "==", "=");
     case '>': MATCH_2_RETURN_SYMBOLS('=', '>', GE, BITWISE_RIGHT_SHIFT, GT, ">=", ">>", ">");
     case '<': MATCH_2_RETURN_SYMBOLS('=', '<', LE, BITWISE_LEFT_SHIFT, LT, "<=", "<<", "<");
     case '|': MATCH_1_RETURN_SYMBOLS('|', OR, BITWISE_OR, "||", "|");
     case '&': MATCH_1_RETURN_SYMBOLS('&', AND, AMPRESAND, "&&", "&");
     case '!': MATCH_1_RETURN_SYMBOLS('=', NOTEQ, NOT, "!=", "!");
     case '%': MATCH_1_RETURN_SYMBOLS('=', MODEQ, MOD, "%=", "%");
     case ':': RETURN_SYMBOLS(COLON, ":");
     case '?': RETURN_SYMBOLS(QUES, "?");
  }
  t.type = ILLEGAL;
  return t;
}

vector<Token> Lexer::tokenize(){
  while(!isAtEnd()){
    skipWhiteSpace();
    if(isAtEnd()) break;

    if(isdigit(peek())){
      tokens.push_back(number());
    } else if(peek() == '\"'){
      tokens.push_back(str());
    } else if(isalpha(peek()) || peek() == '_'){
      tokens.push_back(identifier());
    } else {
      Token t = symbols();
      if(t.type == ILLEGAL && !t.as.interned_str) continue;
      tokens.push_back(t);
    }
  }

  tokens.push_back({EoF, line, col, lineStart});
  return tokens;
}

