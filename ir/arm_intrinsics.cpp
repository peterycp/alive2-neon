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


enum class ARMBinOpTypeRole { Op0, Op1, Ret };

static bool shape_uses_fp(IR::ARMIntrinBinOp::Op op, ARMBinOpTypeRole role) {
  using Op = IR::ARMIntrinBinOp::Op;
  switch (op) {
  case Op::aarch64_neon_fabd_v4f16:
  case Op::aarch64_neon_fabd_v8f16:
  case Op::aarch64_neon_fabd_v2f32:
  case Op::aarch64_neon_fabd_v4f32:
  case Op::aarch64_neon_fabd_v1f64:
  case Op::aarch64_neon_fabd_v2f64:
  
  case Op::aarch64_neon_faddp_v4f16:
  case Op::aarch64_neon_faddp_v8f16:
  case Op::aarch64_neon_faddp_v2f32:
  case Op::aarch64_neon_faddp_v4f32:
  case Op::aarch64_neon_faddp_v2f64:

  case Op::aarch64_neon_fmaxp_v4f16:
  case Op::aarch64_neon_fmaxp_v8f16:
  case Op::aarch64_neon_fmaxp_v2f32:
  case Op::aarch64_neon_fmaxp_v4f32:
  case Op::aarch64_neon_fmaxp_v2f64:

  case Op::aarch64_neon_fminp_v4f16:
  case Op::aarch64_neon_fminp_v8f16:
  case Op::aarch64_neon_fminp_v2f32:
  case Op::aarch64_neon_fminp_v4f32:
  case Op::aarch64_neon_fminp_v2f64:

  case Op::aarch64_neon_fmaxnmp_v4f16:
  case Op::aarch64_neon_fmaxnmp_v8f16:
  case Op::aarch64_neon_fmaxnmp_v2f32:
  case Op::aarch64_neon_fmaxnmp_v4f32:
  case Op::aarch64_neon_fmaxnmp_v2f64:

  case Op::aarch64_neon_fminnmp_v4f16:
  case Op::aarch64_neon_fminnmp_v8f16:
  case Op::aarch64_neon_fminnmp_v2f32:
  case Op::aarch64_neon_fminnmp_v4f32:
  case Op::aarch64_neon_fminnmp_v2f64:

  case Op::aarch64_neon_frecps_v4f16:
  case Op::aarch64_neon_frecps_v8f16:
  case Op::aarch64_neon_frecps_v2f32:
  case Op::aarch64_neon_frecps_v4f32:
  case Op::aarch64_neon_frecps_v1f64:
  case Op::aarch64_neon_frecps_v2f64:

  case Op::aarch64_neon_frsqrts_v4f16:
  case Op::aarch64_neon_frsqrts_v8f16:
  case Op::aarch64_neon_frsqrts_v2f32:
  case Op::aarch64_neon_frsqrts_v4f32:
  case Op::aarch64_neon_frsqrts_v1f64:
  case Op::aarch64_neon_frsqrts_v2f64:

    return true;

  case Op::aarch64_neon_facge_v4f16:
  case Op::aarch64_neon_facge_v8f16:
  case Op::aarch64_neon_facge_v2f32:
  case Op::aarch64_neon_facge_v4f32:
  case Op::aarch64_neon_facge_v1f64:
  case Op::aarch64_neon_facge_v2f64:
  case Op::aarch64_neon_facgt_v4f16:
  case Op::aarch64_neon_facgt_v8f16:
  case Op::aarch64_neon_facgt_v2f32:
  case Op::aarch64_neon_facgt_v4f32:
  case Op::aarch64_neon_facgt_v1f64:
  case Op::aarch64_neon_facgt_v2f64:
    return role != ARMBinOpTypeRole::Ret;

  default:
    return false;
  }

}

static bool is_arm_fmaxp(IR::ARMIntrinBinOp::Op op) {
  using Op = IR::ARMIntrinBinOp::Op;
  switch (op) {
  case Op::aarch64_neon_fmaxp_v4f16:
  case Op::aarch64_neon_fmaxp_v8f16:
  case Op::aarch64_neon_fmaxp_v2f32:
  case Op::aarch64_neon_fmaxp_v4f32:
  case Op::aarch64_neon_fmaxp_v2f64:
    return true;
  default:
    return false;
  }
}

static bool is_arm_fmaxnmp(IR::ARMIntrinBinOp::Op op) {
  using Op = IR::ARMIntrinBinOp::Op;
  switch (op) {
  case Op::aarch64_neon_fmaxnmp_v4f16:
  case Op::aarch64_neon_fmaxnmp_v8f16:
  case Op::aarch64_neon_fmaxnmp_v2f32:
  case Op::aarch64_neon_fmaxnmp_v4f32:
  case Op::aarch64_neon_fmaxnmp_v2f64:
    return true;
  default:
    return false;
  }
}

// 1. 任一输入是 NaN 时，传播该 NaN
// 2. 两边都是 0 时，fminimum 取 -0，fmaximum 取 +0（按符号规则决定）
// 3. 否则按 ordered 比较取较大/较小值
static expr arm_fminimum_fmaximum_bits(const expr &a_bits,
                                       const expr &b_bits,
                                       const expr &a_fp,
                                       const expr &b_fp,
                                       bool min,
                                       unsigned elemBits) {
  expr zpos = expr::mkUInt(0, elemBits);
  expr zneg = expr::mkUInt(1ULL << (elemBits - 1), elemBits);

  expr cmp = min ? a_fp.fole(b_fp) : a_fp.foge(b_fp);

  expr neg_cond =
    min ? (a_fp.isFPNegative() || b_fp.isFPNegative())
        : (a_fp.isFPNegative() && b_fp.isFPNegative());

  expr e = expr::mkIf(a_fp.isFPZero() && b_fp.isFPZero(),
                      expr::mkIf(neg_cond, zneg, zpos),
                      expr::mkIf(cmp, a_bits, b_bits));

  return expr::mkIf(a_fp.isNaN(), a_bits,
                    expr::mkIf(b_fp.isNaN(), b_bits, e));
}

// fmaxnm/fminnm 的 pairwise 版本：
// 1. 只有一边是 NaN 时，返回另一边的数值；
// 2. 两边都是 NaN 时，保留第一个 NaN；
// 3. 两边都是 0 时，沿用 fmaximum/fminimum 的 signed zero 规则；
// 4. 其余情况按 ordered 比较取较大/较小值。
static expr arm_fminnum_fmaxnum_bits(const expr &a_bits,
                                     const expr &b_bits,
                                     const expr &a_fp,
                                     const expr &b_fp,
                                     bool min,
                                     unsigned elemBits) {
  expr both_numbers = arm_fminimum_fmaximum_bits(a_bits, b_bits, a_fp, b_fp,
                                                min, elemBits);

  return expr::mkIf(a_fp.isNaN(),
                    expr::mkIf(b_fp.isNaN(), a_bits, b_bits),
                    expr::mkIf(b_fp.isNaN(), a_bits, both_numbers));
}

static uint64_t arm_fp_const_bits(unsigned elemBits, unsigned which) {
  // which: 2 -> 2.0, 3 -> 3.0, 5 -> 0.5
  switch (elemBits) {
  case 16:
    if (which == 2) return 0x4000;
    if (which == 3) return 0x4200;
    if (which == 5) return 0x3800;
    break;
  case 32:
    if (which == 2) return 0x40000000ULL;
    if (which == 3) return 0x40400000ULL;
    if (which == 5) return 0x3f000000ULL;
    break;
  case 64:
    if (which == 2) return 0x4000000000000000ULL;
    if (which == 3) return 0x4008000000000000ULL;
    if (which == 5) return 0x3fe0000000000000ULL;
    break;
  default:
    break;
  }
  UNREACHABLE();
}


static const char *arm_scalar_binop_names[] = {
#define PROCESS(NAME, RETBITS, ABITS, BBITS) #NAME,
#include "arm_intrinsics_scalar_binop.inc"
#undef PROCESS
};

static uint8_t arm_scalar_ret_bits(IR::ARMIntrinScalarBinOp::Op op) {
  switch (op) {
#define PROCESS(NAME, RETBITS, ABITS, BBITS) \
  case IR::ARMIntrinScalarBinOp::NAME: return RETBITS;
#include "arm_intrinsics_scalar_binop.inc"
#undef PROCESS
  }
  UNREACHABLE();
}

static uint8_t arm_scalar_a_bits(IR::ARMIntrinScalarBinOp::Op op) {
  switch (op) {
#define PROCESS(NAME, RETBITS, ABITS, BBITS) \
  case IR::ARMIntrinScalarBinOp::NAME: return ABITS;
#include "arm_intrinsics_scalar_binop.inc"
#undef PROCESS
  }
  UNREACHABLE();
}

static uint8_t arm_scalar_b_bits(IR::ARMIntrinScalarBinOp::Op op) {
  switch (op) {
#define PROCESS(NAME, RETBITS, ABITS, BBITS) \
  case IR::ARMIntrinScalarBinOp::NAME: return BBITS;
#include "arm_intrinsics_scalar_binop.inc"
#undef PROCESS
  }
  UNREACHABLE();
}

static bool arm_scalar_ret_is_fp(IR::ARMIntrinScalarBinOp::Op op) {
  switch (op) {
  case IR::ARMIntrinScalarBinOp::aarch64_sisd_fabd_f32:
  case IR::ARMIntrinScalarBinOp::aarch64_sisd_fabd_f64:
  case IR::ARMIntrinScalarBinOp::aarch64_neon_frecps_f32:
  case IR::ARMIntrinScalarBinOp::aarch64_neon_frecps_f64:
  case IR::ARMIntrinScalarBinOp::aarch64_neon_frsqrts_f32:
  case IR::ARMIntrinScalarBinOp::aarch64_neon_frsqrts_f64:
    return true;
  case IR::ARMIntrinScalarBinOp::aarch64_neon_facge_f32:
  case IR::ARMIntrinScalarBinOp::aarch64_neon_facge_f64:
  case IR::ARMIntrinScalarBinOp::aarch64_neon_facgt_f32:
  case IR::ARMIntrinScalarBinOp::aarch64_neon_facgt_f64:
    return false;
  }
  UNREACHABLE();
}

static const char *arm_unary_red_names[] = {
#define PROCESS(NAME, RETBITS, LANES, ELEM_BITS) #NAME,
#include "arm_intrinsics_unary_reduction.inc"
#undef PROCESS
};

static uint8_t arm_unary_red_elem_bits(IR::ARMIntrinUnaryReductionOp::Op op) {
  switch (op) {
#define PROCESS(NAME, RETBITS, LANES, ELEM_BITS) \
  case IR::ARMIntrinUnaryReductionOp::NAME: return ELEM_BITS;
#include "arm_intrinsics_unary_reduction.inc"
#undef PROCESS
  }
  UNREACHABLE();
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
  const char *name = nullptr;  // 先初始化，避免编译器警告

  switch (op) {
#define PROCESS(NAME, A, B, C, D, E, F)                                        \
  case NAME:                                                                   \
    name = #NAME;                                                              \
    break;
#include "arm_intrinsics_binop.inc"
#undef PROCESS
  default:
    UNREACHABLE();  // 不符合要求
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
  case aarch64_neon_sabd_v8i8:
  case aarch64_neon_sabd_v16i8:
  case aarch64_neon_sabd_v4i16:
  case aarch64_neon_sabd_v8i16:
  case aarch64_neon_sabd_v2i32:
  case aarch64_neon_sabd_v4i32: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;
    unsigned elemBits  = binop_shape_ret[op].second;
    unsigned wideBits  = elemBits * 2;

    for (unsigned i = 0; i != laneCount; ++i) {
      auto ai = aty->extract(av, i);
      auto bi = bty->extract(bv, i);

      
      expr a_wide = ai.value.sext(wideBits);
      expr b_wide = bi.value.sext(wideBits);
      expr diff   = a_wide - b_wide;
      expr abs_v  = diff.abs();
      expr lane   = abs_v.extract(elemBits - 1, 0);

      vals.emplace_back(std::move(lane), ai.non_poison && bi.non_poison);
    }

    return rty->aggregateVals(vals);
  }

  case aarch64_neon_fabd_v4f16:
  case aarch64_neon_fabd_v8f16:
  case aarch64_neon_fabd_v2f32:
  case aarch64_neon_fabd_v4f32:
  case aarch64_neon_fabd_v1f64:
  case aarch64_neon_fabd_v2f64: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;
    expr rm = expr::rne();

    for (unsigned i = 0; i != laneCount; ++i) {
      auto ai = aty->extract(av, i);
      auto bi = bty->extract(bv, i);

      auto &fty = *aty->getChild(i).getAsFloatType();

      // aggregate 里取出的 lane 是 bitvector；
      // 做浮点运算前必须先按对应元素类型解释成 FP sort。
      expr fp_a = fty.getFloat(ai.value);
      expr fp_b = fty.getFloat(bi.value);

      // FABD = abs(a - b)，结果再转回 bitvector，才能放回 aggregateVals。
      expr lane = fp_a.fsub(fp_b, rm).fabs().float2BV();

      vals.emplace_back(std::move(lane), ai.non_poison && bi.non_poison);
    }

    return rty->aggregateVals(vals);
  }
  case aarch64_neon_faddp_v4f16:
  case aarch64_neon_faddp_v8f16:
  case aarch64_neon_faddp_v2f32:
  case aarch64_neon_faddp_v4f32:
  case aarch64_neon_faddp_v2f64: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;
    unsigned half = laneCount / 2;
    expr rm = expr::rne();

    for (unsigned i = 0; i != laneCount; ++i) {
      bool from_a = i < half;
      unsigned pair_idx = i % half;
      unsigned lane0 = 2 * pair_idx;
      unsigned lane1 = lane0 + 1;

      auto *src_ty = from_a ? aty : bty;
      auto &src_v  = from_a ? av  : bv;

      auto x = src_ty->extract(src_v, lane0);
      auto y = src_ty->extract(src_v, lane1);

      auto &fty = *src_ty->getChild(lane0).getAsFloatType();
      expr fx = fty.getFloat(x.value);
      expr fy = fty.getFloat(y.value);

      // 先用浮点 sort 做 fadd，再把结果转回 bitvector，塞回 aggregateVals
      vals.emplace_back(fx.fadd(fy, rm).float2BV(),
                        x.non_poison && y.non_poison);
    }
    return rty->aggregateVals(vals);
  }
  
  case aarch64_neon_fmaxp_v4f16:
  case aarch64_neon_fmaxp_v8f16:
  case aarch64_neon_fmaxp_v2f32:
  case aarch64_neon_fmaxp_v4f32:
  case aarch64_neon_fmaxp_v2f64:
  case aarch64_neon_fminp_v4f16:
  case aarch64_neon_fminp_v8f16:
  case aarch64_neon_fminp_v2f32:
  case aarch64_neon_fminp_v4f32:
  case aarch64_neon_fminp_v2f64: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;
    unsigned elemBits  = binop_shape_ret[op].second;
    unsigned half = laneCount / 2;
    bool is_max = is_arm_fmaxp(op);

    for (unsigned i = 0; i != laneCount; ++i) {
      bool from_a = i < half;
      unsigned pair_idx = i % half;
      unsigned lane0 = 2 * pair_idx;
      unsigned lane1 = lane0 + 1;

      auto *src_ty = from_a ? aty : bty;
      auto &src_v  = from_a ? av  : bv;

      auto x = src_ty->extract(src_v, lane0);
      auto y = src_ty->extract(src_v, lane1);

      auto &fty = *src_ty->getChild(lane0).getAsFloatType();
      expr fx = fty.getFloat(x.value);
      expr fy = fty.getFloat(y.value);

      expr lane =
        is_max
          ? arm_fminimum_fmaximum_bits(x.value, y.value, fx, fy, false, elemBits)
          : arm_fminimum_fmaximum_bits(x.value, y.value, fx, fy, true, elemBits);

      vals.emplace_back(std::move(lane), x.non_poison && y.non_poison);
    }
    return rty->aggregateVals(vals);
  }

  case aarch64_neon_fmaxnmp_v4f16:
  case aarch64_neon_fmaxnmp_v8f16:
  case aarch64_neon_fmaxnmp_v2f32:
  case aarch64_neon_fmaxnmp_v4f32:
  case aarch64_neon_fmaxnmp_v2f64:
  case aarch64_neon_fminnmp_v4f16:
  case aarch64_neon_fminnmp_v8f16:
  case aarch64_neon_fminnmp_v2f32:
  case aarch64_neon_fminnmp_v4f32:
  case aarch64_neon_fminnmp_v2f64: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;
    unsigned elemBits  = binop_shape_ret[op].second;
    unsigned half = laneCount / 2;
    bool is_max = is_arm_fmaxnmp(op);

    for (unsigned i = 0; i != laneCount; ++i) {
      bool from_a = i < half;
      unsigned pair_idx = i % half;
      unsigned lane0 = 2 * pair_idx;
      unsigned lane1 = lane0 + 1;

      auto *src_ty = from_a ? aty : bty;
      auto &src_v  = from_a ? av  : bv;

      auto x = src_ty->extract(src_v, lane0);
      auto y = src_ty->extract(src_v, lane1);

      auto &fty = *src_ty->getChild(lane0).getAsFloatType();
      expr fx = fty.getFloat(x.value);
      expr fy = fty.getFloat(y.value);

      expr lane =
        is_max
          ? arm_fminnum_fmaxnum_bits(x.value, y.value, fx, fy, false, elemBits)
          : arm_fminnum_fmaxnum_bits(x.value, y.value, fx, fy, true, elemBits);

      vals.emplace_back(std::move(lane), x.non_poison && y.non_poison);
    }
    return rty->aggregateVals(vals);
  }

  case aarch64_neon_frecps_v4f16:
  case aarch64_neon_frecps_v8f16:
  case aarch64_neon_frecps_v2f32:
  case aarch64_neon_frecps_v4f32:
  case aarch64_neon_frecps_v1f64:
  case aarch64_neon_frecps_v2f64:
  case aarch64_neon_frsqrts_v4f16:
  case aarch64_neon_frsqrts_v8f16:
  case aarch64_neon_frsqrts_v2f32:
  case aarch64_neon_frsqrts_v4f32:
  case aarch64_neon_frsqrts_v1f64:
  case aarch64_neon_frsqrts_v2f64: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;
    unsigned elemBits  = binop_shape_ret[op].second;
    bool is_rsqrt =
      op == aarch64_neon_frsqrts_v4f16 ||
      op == aarch64_neon_frsqrts_v8f16 ||
      op == aarch64_neon_frsqrts_v2f32 ||
      op == aarch64_neon_frsqrts_v4f32 ||
      op == aarch64_neon_frsqrts_v1f64 ||
      op == aarch64_neon_frsqrts_v2f64;
    expr rm = expr::rne();

    for (unsigned i = 0; i != laneCount; ++i) {
      auto ai = aty->extract(av, i);
      auto bi = bty->extract(bv, i);

      auto &fty = *aty->getChild(i).getAsFloatType();
      expr fp_a = fty.getFloat(ai.value);
      expr fp_b = fty.getFloat(bi.value);

      expr prod = fp_a.fmul(fp_b, rm);
      expr c = fty.getFloat(expr::mkUInt(
        arm_fp_const_bits(elemBits, is_rsqrt ? 3 : 2), elemBits));
      expr lane = c.fsub(prod, rm);

      if (is_rsqrt) {
        expr half = fty.getFloat(expr::mkUInt(arm_fp_const_bits(elemBits, 5),
                                             elemBits));
        lane = lane.fmul(half, rm);
      }

      vals.emplace_back(lane.float2BV(), ai.non_poison && bi.non_poison);
    }
    return rty->aggregateVals(vals);
  }

  case aarch64_neon_facge_v4f16:
  case aarch64_neon_facge_v8f16:
  case aarch64_neon_facge_v2f32:
  case aarch64_neon_facge_v4f32:
  case aarch64_neon_facge_v1f64:
  case aarch64_neon_facge_v2f64:
  case aarch64_neon_facgt_v4f16:
  case aarch64_neon_facgt_v8f16:
  case aarch64_neon_facgt_v2f32:
  case aarch64_neon_facgt_v4f32:
  case aarch64_neon_facgt_v1f64:
  case aarch64_neon_facgt_v2f64: {
    vector<StateValue> vals;
    unsigned laneCount = binop_shape_ret[op].first;
    unsigned elemBits  = binop_shape_ret[op].second;

  //   facge: |a| >= |b|
  //   facgt: |a| >  |b|
    bool is_ge =
      op == aarch64_neon_facge_v4f16 ||
      op == aarch64_neon_facge_v8f16 ||
      op == aarch64_neon_facge_v2f32 ||
      op == aarch64_neon_facge_v4f32 ||
      op == aarch64_neon_facge_v1f64 ||
      op == aarch64_neon_facge_v2f64;

    for (unsigned i = 0; i != laneCount; ++i) {
      auto ai = aty->extract(av, i);
      auto bi = bty->extract(bv, i);

      auto &fty = *aty->getChild(i).getAsFloatType();


      // 先把两个输入 lane 取绝对值，再做 ordered 浮点比较。
      // 这里用 foge / fogt，对应 LLVM 测试里写的 oge / ogt 语义。

      expr fp_a = fty.getFloat(ai.value);
      expr fp_b = fty.getFloat(bi.value);

      expr cond = is_ge ? fp_a.fabs().foge(fp_b.fabs())
                        : fp_a.fabs().fogt(fp_b.fabs());

      
      // facge/facgt 的返回值不是 i1，而是“整型掩码向量”：
      //   true  -> 该 lane 全1
      //   false -> 该 lane 全0

      expr all_ones = expr::mkUInt(~0ULL, elemBits);
      expr zero     = expr::mkUInt(0, elemBits);
      expr mask     = expr::mkIf(cond, all_ones, zero);

      vals.emplace_back(std::move(mask), ai.non_poison && bi.non_poison);
    }
    return rty->aggregateVals(vals);
  }

  default:
    UNREACHABLE();
  
  }
}

expr ARMIntrinBinOp::getTypeConstraints(const Function &f) const {
    auto enforce_shape = [](const Type &ty,
                          const pair<uint8_t, uint8_t> &shape,
                          bool fp) -> expr {


    auto elem_ok = [&](const Type &elem_ty) -> expr {
      return fp
               ? (elem_ty.enforceFloatType() &&
                  elem_ty.scalarSize() == shape.second)
               : elem_ty.enforceIntType(shape.second);
    };

    if (auto *aty = ty.getAsAggregateType()) {
      return ty.enforceVectorType([&](auto &elem_ty) {
               return elem_ok(elem_ty);
             }) &&
             aty->numElements() == shape.first;
    }

    // 非 aggregate 时才按 scalar 检查。
    if (shape.first != 1)
      return false;

    return elem_ok(ty);
  };

  return Value::getTypeConstraints() &&
         enforce_shape(a->getType(), binop_shape_op0[op],
                       shape_uses_fp(op, ARMBinOpTypeRole::Op0)) &&
         enforce_shape(b->getType(), binop_shape_op1[op],
                       shape_uses_fp(op, ARMBinOpTypeRole::Op1)) &&
         enforce_shape(getType(), binop_shape_ret[op],
                       shape_uses_fp(op, ARMBinOpTypeRole::Ret));
}

std::unique_ptr<Instr> ARMIntrinBinOp::dup(Function &f,
                                           const std::string &suffix) const {
  return std::make_unique<ARMIntrinBinOp>(getType(),
                                          getName() + suffix,
                                          *a, *b, op);
}


std::vector<Value *> ARMIntrinScalarBinOp::operands() const {
  return {a, b};
}

bool ARMIntrinScalarBinOp::propagatesPoison() const {
  return true;
}

bool ARMIntrinScalarBinOp::hasSideEffects() const {
  return false;
}

void ARMIntrinScalarBinOp::rauw(const Value &what, Value &with) {
  RAUW(a);
  RAUW(b);
}

void ARMIntrinScalarBinOp::print(std::ostream &os) const {
  os << getName() << " = " << arm_scalar_binop_names[op]
     << ' ' << *a << ", " << *b;
}

smt::expr ARMIntrinScalarBinOp::getTypeConstraints(const Function &f) const {
  auto enforce_scalar = [](const Type &ty, uint8_t bits, bool fp) -> expr {
    return fp ? (ty.enforceFloatType() && ty.scalarSize() == bits)
              : ty.enforceIntType(bits);
  };

  return Value::getTypeConstraints() &&
         enforce_scalar(a->getType(), arm_scalar_a_bits(op), true) &&
         enforce_scalar(b->getType(), arm_scalar_b_bits(op), true) &&
         enforce_scalar(getType(), arm_scalar_ret_bits(op),
                        arm_scalar_ret_is_fp(op));
}

StateValue ARMIntrinScalarBinOp::toSMT(State &s) const {
  auto &av = s[*a];
  auto &bv = s[*b];
  expr np = av.non_poison && bv.non_poison;

  auto *fty = a->getType().getAsFloatType();
  assert(fty && "ARMIntrinScalarBinOp expects scalar floating operands");

  expr fp_a = fty->getFloat(av.value);
  expr fp_b = fty->getFloat(bv.value);
  expr rm = expr::rne();

  switch (op) {
  case aarch64_sisd_fabd_f32:
  case aarch64_sisd_fabd_f64: {
    expr r = fp_a.fsub(fp_b, rm).fabs();
    return {r.float2BV(), std::move(np)};
  }

  case aarch64_neon_facge_f32:
  case aarch64_neon_facge_f64: {
    unsigned bits = arm_scalar_ret_bits(op);
    expr all_ones = expr::mkUInt(~0ULL, bits);
    expr zero = expr::mkUInt(0, bits);
    expr cond = fp_a.fabs().foge(fp_b.fabs());
    return {expr::mkIf(cond, all_ones, zero), std::move(np)};
  }

  case aarch64_neon_facgt_f32:
  case aarch64_neon_facgt_f64: {
    unsigned bits = arm_scalar_ret_bits(op);
    expr all_ones = expr::mkUInt(~0ULL, bits);
    expr zero = expr::mkUInt(0, bits);
    expr cond = fp_a.fabs().fogt(fp_b.fabs());
    return {expr::mkIf(cond, all_ones, zero), std::move(np)};
  }

  case aarch64_neon_frecps_f32:
  case aarch64_neon_frecps_f64: {
    unsigned bits = arm_scalar_ret_bits(op);
    expr two = fty->getFloat(expr::mkUInt(arm_fp_const_bits(bits, 2), bits));
    expr prod = fp_a.fmul(fp_b, rm);
    expr r = two.fsub(prod, rm);
    return {r.float2BV(), std::move(np)};
  }

  case aarch64_neon_frsqrts_f32:
  case aarch64_neon_frsqrts_f64: {
    unsigned bits = arm_scalar_ret_bits(op);
    expr three = fty->getFloat(expr::mkUInt(arm_fp_const_bits(bits, 3), bits));
    expr half = fty->getFloat(expr::mkUInt(arm_fp_const_bits(bits, 5), bits));
    expr prod = fp_a.fmul(fp_b, rm);
    expr r = three.fsub(prod, rm).fmul(half, rm);
    return {r.float2BV(), std::move(np)};
  }
  }

  UNREACHABLE();
}

std::unique_ptr<Instr> ARMIntrinScalarBinOp::dup(Function &f,
                                                 const std::string &suffix) const {
  return std::make_unique<ARMIntrinScalarBinOp>(getType(), getName() + suffix,
                                                *a, *b, op);
}

std::vector<Value *> ARMIntrinUnaryReductionOp::operands() const {
  return {a};
}

bool ARMIntrinUnaryReductionOp::propagatesPoison() const {
  return true;
}

bool ARMIntrinUnaryReductionOp::hasSideEffects() const {
  return false;
}

void ARMIntrinUnaryReductionOp::rauw(const Value &what, Value &with) {
  RAUW(a);
}

void ARMIntrinUnaryReductionOp::print(std::ostream &os) const {
  os << getName() << " = " << arm_unary_red_names[op] << ' ' << *a;
}

smt::expr ARMIntrinUnaryReductionOp::getTypeConstraints(const Function &f) const {
  auto *aty = a->getType().getAsAggregateType();
  if (!aty)
    return false;

  return Value::getTypeConstraints() &&
         a->getType().enforceVectorType([&](auto &elem_ty) {
           return elem_ty.enforceFloatType() &&
                  elem_ty.scalarSize() == arm_unary_red_elem_bits(op);
         }) &&
         aty->numElements() == 2 &&
         getType().enforceFloatType() &&
         getType().scalarSize() == arm_unary_red_elem_bits(op);
}

StateValue ARMIntrinUnaryReductionOp::toSMT(State &s) const {
  auto &av = s[*a];
  auto *aty = a->getType().getAsAggregateType();
  assert(aty && "ARMIntrinUnaryReductionOp expects vector operand");

  auto lane0 = aty->extract(av, 0);
  auto lane1 = aty->extract(av, 1);
  auto *fty = aty->getChild(0).getAsFloatType();
  assert(fty);

  expr x = fty->getFloat(lane0.value);
  expr y = fty->getFloat(lane1.value);
  expr rm = expr::rne();

  switch (op) {
  case aarch64_neon_faddp_reduce_f32:
  case aarch64_neon_faddp_reduce_f64: {
    expr r = x.fadd(y, rm);
    return {r.float2BV(), lane0.non_poison && lane1.non_poison};
  }
  }

  UNREACHABLE();
}

std::unique_ptr<Instr>
ARMIntrinUnaryReductionOp::dup(Function &f, const std::string &suffix) const {
  return std::make_unique<ARMIntrinUnaryReductionOp>(getType(),
                                                     getName() + suffix,
                                                     *a, op);
}


} // namespace IR