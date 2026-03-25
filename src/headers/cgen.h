#pragma once

#include "../utils/interner.h"
#include "ir.h"
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>
#include "sema.h"


struct CGen {
  std::vector<TAC>& code;
  std::unordered_set<std::string> declared_vars;
  std::ofstream out;

  CGen(std::vector<TAC>& code, const std::string& filename) : code(code), out(filename) {}

  void generate();

  void emitTAC(const TAC& inst);
  void declareIfNeeded(const std::string& temp, const std::string& ctype);
  std::string c_type(TypeExpr* t);
};
