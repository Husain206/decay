#pragma once
#include "util.h"
#include <vector>
#include <unordered_map>

//
// interner
// 

struct interner_id {
  std::unordered_map<std::string, u32> pool;
  std::vector<std::string> from_id;

   // TODO: maybe we could compute hashing during lexing?
   u32 intern(const std::string& str){
    auto it = pool.find(str);
    if(it != pool.end()) return it->second;
    u32 id = (u32)from_id.size();
    from_id.push_back(str);
    std::string_view view = from_id.back();
    pool.emplace(view, id);
    return id;
  }

  std::string_view view(const u32 id) {
    return (id < from_id.size()) ? std::string_view(from_id[id]) : std::string_view{};
  }
};

