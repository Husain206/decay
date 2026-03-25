#include "utils/util.h"


bool read_file(const std::string filename, std::string* source){
  if(filename.size() < 4 || filename.substr(filename.size() - 4) != ".dcy"){
    std::cerr << "file extension must end with '.dcy'\n";
    return false;
  }
  std::ifstream file(filename);
  if(!file.is_open()){
    std::cerr << "\033[31mError:\033[0m Could not open file '" << filename << "'\n";
    return false;
  }
  std::ostringstream buf;
  buf << file.rdbuf();
  *source = buf.str();
  return true;
}

