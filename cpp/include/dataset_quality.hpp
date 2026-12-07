#pragma once
#include <cmath>
#include <cstddef>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>
namespace steward {
struct Rule { bool required; bool unique; double minimum; double maximum; bool numeric; };
inline std::vector<std::string> validate(const std::vector<std::string>& cells,const Rule& r) {
 if(cells.size()>10000) throw std::invalid_argument("row limit exceeded");
 std::vector<std::string> errors; std::set<std::string> seen;
 for(std::size_t i=0;i<cells.size();++i){
  const std::string& s=cells[i];
  if(r.required && s.find_first_not_of(" \t\r\n")==std::string::npos) errors.push_back("required:"+std::to_string(i));
  if(r.unique && !s.empty() && !seen.insert(s).second) errors.push_back("duplicate:"+std::to_string(i));
  if(r.numeric && !s.empty()){
   std::size_t used=0; double v=0;
   try{v=std::stod(s,&used);}catch(...){errors.push_back("number:"+std::to_string(i));continue;}
   if(used!=s.size() || !std::isfinite(v) || v<r.minimum || v>r.maximum) errors.push_back("range:"+std::to_string(i));
  }
 }
 return errors;
}
}