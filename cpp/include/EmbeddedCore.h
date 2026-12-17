#pragma once
#include <stdint.h>
#include <stddef.h>
#include <math.h>

namespace lord_sumi {
enum class Quality { Valid, Missing, OutOfRange, Invalid, Fault };
struct QualitySnapshot { uint32_t accepted, rejected, missing; bool fault; };

class NumericQualityGate {
 public:
  NumericQualityGate(double low, double high)
      : lo_(low), hi_(high), state_{0, 0, 0, false} {
    if (!isfinite(lo_) || !isfinite(hi_) || lo_ > hi_) state_.fault = true;
  }

  Quality inspect(const char* input) {
    if (state_.fault) return Quality::Fault;
    if (state_.accepted == UINT32_MAX || state_.rejected == UINT32_MAX ||
        state_.missing == UINT32_MAX) {
      state_.fault = true;
      return Quality::Fault;
    }
    if (!input) return missing();
    size_t begin = 0;
    size_t end = 0;
    while (input[end] != '\0') {
      if (end >= 32) return invalid();
      ++end;
    }
    while (begin < end && is_space(input[begin])) ++begin;
    while (end > begin && is_space(input[end - 1])) --end;
    if (begin == end) return missing();

    size_t i = begin;
    bool negative = false;
    if (input[i] == '+' || input[i] == '-') {
      negative = input[i] == '-';
      ++i;
    }
    bool dot = false;
    bool digit = false;
    double value = 0.0;
    double place = 0.1;
    for (; i < end; ++i) {
      const char ch = input[i];
      if (ch == '.' && !dot) { dot = true; continue; }
      if (ch < '0' || ch > '9') return invalid();
      digit = true;
      const int d = ch - '0';
      if (!dot) value = value * 10.0 + static_cast<double>(d);
      else { value += static_cast<double>(d) * place; place *= 0.1; }
      if (!isfinite(value)) return invalid();
    }
    if (!digit) return invalid();
    if (negative) value = -value;
    if (value < lo_ || value > hi_) {
      ++state_.rejected;
      return Quality::OutOfRange;
    }
    ++state_.accepted;
    return Quality::Valid;
  }

  QualitySnapshot snapshot() const { return state_; }

 private:
  static bool is_space(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
  }
  Quality missing() {
    ++state_.missing;
    ++state_.rejected;
    return Quality::Missing;
  }
  Quality invalid() {
    ++state_.rejected;
    return Quality::Invalid;
  }
  double lo_, hi_;
  QualitySnapshot state_;
};
}  // namespace lord_sumi
