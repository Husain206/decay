#include "headers/sema.h"
using namespace std;

Symbol* Scope::lookup(u32 name){
  if(auto it = symbols.find(name); it != symbols.end()) return &it->second;

  return parent ? parent->lookup(name) : nullptr;
}


bool Scope::insert(uint32_t name, Symbol sym){
  if(symbols.count(name)) return false; // already exists in this scope
  symbols[name] = std::move(sym);
  return true;
}


void SemaCtx::enter_scope(){
    Scope* new_scope = new Scope;
    new_scope->parent = current_scope;
    current_scope = new_scope;
}

void SemaCtx::leave_scope(){
  Scope* old_scope = current_scope;
  current_scope = old_scope->parent;
  delete old_scope;
}


// For shadowing warning (not same scope):

// Scope* parent_scope = current_scope->parent;
// while(parent_scope){
//     if(parent_scope->symbols.count(name)){
        // std::cerr << "Warning: variable " << interner->view(name) << " shadows outer variable\n";
//         break;
//     }
//     parent_scope = parent_scope->parent;
// }

bool SemaCtx::declare_variable(u32 name, TypeExpr* type){
  if(current_scope->symbols.count(name)){
    error(type->token, "variable redeclared in same scope\n");
    return false;
  }
  Scope* parent_scope = current_scope->parent;
  while(parent_scope){
    if(parent_scope->symbols.count(name)){
        std::cerr << "Warning: variable " << interner->view(name) << " shadows outer variable\n";
        break;
    }
    parent_scope = parent_scope->parent;
  }
  
  Symbol sym;
  sym.kind = SymbolKind::SYM_VAR;
  sym.type = type;
  return current_scope->insert(name, std::move(sym));
  // Returns false if the variable already exists in the same scope.
}  

bool SemaCtx::declare_function(u32 name, vector<TypeExpr*>& params, TypeExpr* ret_type, bool variadic){
  Symbol sym;
  sym.kind = SymbolKind::SYM_FN;
  sym.param_types = params;
  sym.ret_type = ret_type;
  sym.is_variadic = variadic;
  return current_scope->insert(name, std::move(sym));
}
