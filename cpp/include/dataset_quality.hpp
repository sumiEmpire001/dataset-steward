#pragma once
#include <cmath>
#include <cstddef>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace steward {
struct Rule {
  bool required;
  bool unique;
  double minimum;
  double maximum;
  bool numeric;
};

inline std::string trim_cell(const std::string& value) {
  const std::string whitespace = " \t\r\n\f\v";
  const std::size_t first = value.find_first_not_of(whitespace);
  if (first == std::string::npos) return std::string();
  const std::size_t last = value.find_last_not_of(whitespace);
  return value.substr(first, last - first + 1);
}

inline std::vector<std::string> validate(
    const std::vector<std::string>& cells, const Rule& rule) {
  if (cells.size() > 10000)
    throw std::invalid_argument("row limit exceeded");
  if (rule.numeric &&
      (!std::isfinite(rule.minimum) || !std::isfinite(rule.maximum) ||
       rule.minimum > rule.maximum))
    throw std::invalid_argument("invalid numeric bounds");

  std::vector<std::string> errors;
  std::set<std::string> seen;
  for (std::size_t i = 0; i < cells.size(); ++i) {
    const std::string normalized = trim_cell(cells[i]);
    if (normalized.empty()) {
      if (rule.required) errors.push_back("required:" + std::to_string(i));
      continue;
    }
    if (rule.unique && !seen.insert(normalized).second)
      errors.push_back("duplicate:" + std::to_string(i));

    if (rule.numeric) {
      std::size_t used = 0;
      double value = 0.0;
      try {
        value = std::stod(normalized, &used);
      } catch (...) {
        errors.push_back("number:" + std::to_string(i));
        continue;
      }
      if (used != normalized.size() || !std::isfinite(value))
        errors.push_back("number:" + std::to_string(i));
      else if (value < rule.minimum || value > rule.maximum)
        errors.push_back("range:" + std::to_string(i));
    }
  }
  return errors;
}
}  // namespace steward
