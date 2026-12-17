#include "EmbeddedCore.h"
#include <cassert>
int main() {
  using namespace lord_sumi;
  NumericQualityGate gate(0.0, 100.0);
  assert(gate.inspect("12.5") == Quality::Valid);
  assert(gate.inspect(" 42 ") == Quality::Valid);
  assert(gate.inspect("-1") == Quality::OutOfRange);
  assert(gate.inspect("1e9") == Quality::Invalid);
  assert(gate.inspect("+.") == Quality::Invalid);
  assert(gate.inspect("   ") == Quality::Missing);
  assert(gate.inspect(0) == Quality::Missing);
  const QualitySnapshot s = gate.snapshot();
  assert(s.accepted == 2 && s.rejected == 5 && s.missing == 2);
  NumericQualityGate bad(10.0, 0.0);
  assert(bad.inspect("5") == Quality::Fault);
  NumericQualityGate too_long(0.0, 100.0);
  assert(too_long.inspect("999999999999999999999999999999999") == Quality::Invalid);
  assert(too_long.inspect("101") == Quality::OutOfRange);
  return 0;
}
