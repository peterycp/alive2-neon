#include "ir/arm_intrinsics.h"

using namespace smt;
using namespace std;

// the shape of a vector is stored as <# of lanes, element bits>
static constexpr std::pair<uint8_t, uint8_t> binop_shape_op0[] = {
#define PROCESS(NAME, A, B, C, D, E, F) std::make_pair(C, D),
#include "arm_intrinsics_binop.inc"
#undef PROCESS
};

static constexpr std::pair<uint8_t, uint8_t> binop_shape_op1[] = {
#define PROCESS(NAME, A, B, C, D, E, F) std::make_pair(E, F),
#include "arm_intrinsics_binop.inc"
#undef PROCESS
};

static constexpr std::pair<uint8_t, uint8_t> binop_shape_ret[] = {
#define PROCESS(NAME, A, B, C, D, E, F) std::make_pair(A, B),
#include "arm_intrinsics_binop.inc"
#undef PROCESS
};

// 判断：当前 intrinsic 的 lane 元素是不是浮点类型
static bool is_fp_binop(IR::ARMIntrinBinOp::Op op) {
  switch (op) {
  case IR::ARMIntrinBinOp::aarch64_neon_fabd:
    return true;

  default:
    return false;
  }
}

namespace IR {

vector<Value *> ARMIntrinBinOp::operands() const {
  return {a, b};
}

bool ARMIntrinBinOp::propagatesPoison() const {
  return true;
}

bool ARMIntrinBinOp::hasSideEffects() const {
  return false;
}

void ARMIntrinBinOp::rauw(const Value &what, Value &with) {
  RAUW(a);
  RAUW(b);
}

void ARMIntrinBinOp::print(ostream &os) const {
  const char *name;
  switch (op) {
#define PROCESS(NAME, A, B, C, D, E, F)                                        \
  case NAME:                                                                   \
    name = #NAME;                                                              \
    break;
#include "arm_intrinsics_binop.inc"
#undef PROCESS
  }
  os << getName() << " = " << name << ' ' << *a << ", " << *b;
}

StateValue ARMIntrinBinOp::toSMT(State &s) const {
  auto rty = getType().getAsAggregateType();
  auto aty = a->getType().getAsAggregateType();
  auto bty = b->getType().getAsAggregateType();
  auto &av = s[*a];
  auto &bv = s[*b];

  switch (op) {
  case aarch64_neon_sabd: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;

    auto fn = [](const expr &a, const expr &b) -> expr {
      return (a - b).abs();
    };

    for (unsigned i = 0; i != laneCount; ++i) {
      auto ai = aty->extract(av, i);
      auto bi = bty->extract(bv, i);
      vals.emplace_back(fn(ai.value, bi.value),
                        ai.non_poison && bi.non_poison);
    }
    return rty->aggregateVals(vals);
  }

  case aarch64_neon_fabd: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;
    auto rm = expr::rne();  // 浮点减法先按默认 IEEE 舍入模式做

    for (unsigned i = 0; i != laneCount; ++i) {
      auto ai = aty->extract(av, i);
      auto bi = bty->extract(bv, i);

      // FABD = fabs(a - b)，逐 lane 计算
      expr lane_val = ai.value.fsub(bi.value, rm).fabs();

      // 只要某个输入 lane 是 poison，这个结果 lane 也跟着 poison
      vals.emplace_back(lane_val, ai.non_poison && bi.non_poison);
    }

    return rty->aggregateVals(vals);
  }

 

  default:
    UNREACHABLE();
  }
}

expr ARMIntrinBinOp::getTypeConstraints(const Function &f) const {
  return Value::getTypeConstraints() &&
         (binop_shape_op0[op].first != 1
              ? a->getType().enforceVectorType([this](auto &ty) {
                  return ty.enforceIntType(binop_shape_op0[op].second);
                }) &&
                    a->getType().getAsAggregateType()->numElements() ==
                        binop_shape_op0[op].first
              : a->getType().enforceIntType(binop_shape_op0[op].second)) &&
         (binop_shape_op1[op].first != 1
              ? b->getType().enforceVectorType([this](auto &ty) {
                  return ty.enforceIntType(binop_shape_op1[op].second);
                }) &&
                    b->getType().getAsAggregateType()->numElements() ==
                        binop_shape_op1[op].first
              : b->getType().enforceIntType(binop_shape_op1[op].second)) &&
         (binop_shape_ret[op].first != 1
              ? getType().enforceVectorType([this](auto &ty) {
                  return ty.enforceIntType(binop_shape_ret[op].second);
                }) &&
                    getType().getAsAggregateType()->numElements() ==
                        binop_shape_ret[op].first
              : getType().enforceIntType(binop_shape_ret[op].second));
}

unique_ptr<Instr> ARMIntrinBinOp::dup(Function &f,
                                      const string &suffix) const {
  return make_unique<ARMIntrinBinOp>(getType(), getName() + suffix, *a, *b, op);
}

} // namespace IR