#include "dataset_quality.hpp"
#include <cassert>
int main(){
 using namespace steward;
 Rule r{true,true,0,120,true};
 auto e=validate({"12","18",""},r); assert(e.size()==1 && e[0]=="required:2");
 e=validate({"12","12"},r); assert(e.size()==1 && e[0]=="duplicate:1");
 e=validate({"-1"},r); assert(e.size()==1 && e[0]=="range:0");
 e=validate({"nan"},r); assert(e.size()==1);
 e=validate({"abc"},r); assert(e.size()==1 && e[0]=="number:0");
 return 0;
}