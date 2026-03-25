#pragma once

#include <string>
#include <vector>
#include <iostream>

enum class TACOp {
  Add, Sub, Mul, Div,
  Lt, Le, Gt, Ge, EqEq, Ne,
  Not,
  Mod, And, Or,
  Jz, Jnz, Jmp,
  Store, Load, Alloc,
  FnBegin, FnEnd,
  PrintStr, PrintI64,
  Label, Assign, Call, Return,
};

struct TAC {
  TACOp op;
  std::string dest; // dest temp or label
  std::string arg1;
  std::string arg2;
  std::vector<std::string> args;
  std::vector<std::string> params;
};

struct IR {
    TAC tac;

    int temp_counter = 0;
    int label_counter = 0;
    
    std::string newTemp();
    std::string newLabel();
    
    std::vector<TAC> code;
    
    std::string emitBinOp(TACOp op, const std::string &a, const std::string &b);
    void emitAssign(const std::string &dest, const std::string &src);
    void emitLabel(const std::string &label);
    void emitJmp(const std::string& label);
    void emitJz(const std::string& temp, const std::string& label);
    void emitJnz(const std::string& temp, const std::string &label);
};
