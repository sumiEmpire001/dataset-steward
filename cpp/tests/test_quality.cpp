#include "dataset_quality.hpp"
#include <cassert>
#include <stdexcept>
int main() {
  using namespace steward;
  const Rule rule{true, true, 0.0, 120.0, true};
  auto errors = validate({"12", "18", ""}, rule);
  assert(errors.size() == 1 && errors[0] == "required:2");
  errors = validate({"12", " 12 "}, rule);
  assert(errors.size() == 1 && errors[0] == "duplicate:1");
  errors = validate({"-1"}, rule);
  assert(errors.size() == 1 && errors[0] == "range:0");
  errors = validate({"nan"}, rule);
  assert(errors.size() == 1 && errors[0] == "number:0");
  errors = validate({"abc"}, rule);
  assert(errors.size() == 1 && errors[0] == "number:0");
  errors = validate({"  "}, rule);
  assert(errors.size() == 1 && errors[0] == "required:0");
  errors = validate({" 42 "}, rule);
  assert(errors.empty());
  errors = validate({"", " "}, Rule{false, true, 0.0, 10.0, false});
  assert(errors.empty());
  bool rejected = false;
  try { validate({"1"}, Rule{false, false, 10.0, 0.0, true}); }
  catch (const std::invalid_argument&) { rejected = true; }
  assert(rejected);
  rejected = false;
  try { validate(std::vector<std::string>(10001, "1"), rule); }
  catch (const std::invalid_argument&) { rejected = true; }
  assert(rejected);
  return 0;
}
