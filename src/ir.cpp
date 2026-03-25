#include "headers/ir.h"
#include <string>

using namespace std;

string IR::newTemp(){
  return "t" + to_string(temp_counter++);
}

string IR::newLabel(){
  return "L" + to_string(label_counter++);
}

string IR::emitBinOp(TACOp op, const string &a, const string &b){
  string t = newTemp();
  code.push_back({op, t, a, b});
  return t;
}

void IR::emitAssign(const string &dest, const string &src){
  code.push_back({TACOp::Store, dest, src, ""});
}

void IR::emitLabel(const string &label){
  code.push_back({TACOp::Label, label, "", ""});
}

void IR::emitJmp(const string& label){
  code.push_back({TACOp::Jmp, label, "", ""});
}

void IR::emitJz(const string& temp, const string& label){
  code.push_back({TACOp::Jz, label, temp, ""});
}

void IR::emitJnz(const string& temp, const string &label){
  code.push_back({TACOp::Jnz, label, temp, ""});
}



