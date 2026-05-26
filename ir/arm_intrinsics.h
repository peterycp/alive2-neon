#pragma once

#include "ir/instr.h"

namespace IR {

class ARMIntrinBinOp final : public Instr {
public:
  enum Op {
#define PROCESS(NAME, A, B, C, D, E, F) NAME,
#include "arm_intrinsics_binop.inc"
#undef PROCESS
  };

private:
  Value *a, *b;
  Op op;

public:
  ARMIntrinBinOp(Type &type, std::string &&name, Value &a, Value &b, Op op)
      : Instr(type, std::move(name)), a(&a), b(&b), op(op) {}

  std::vector<Value *> operands() const override;
  bool propagatesPoison() const override;
  bool hasSideEffects() const override;
  void rauw(const Value &what, Value &with) override;
  void print(std::ostream &os) const override;
  StateValue toSMT(State &s) const override;
  smt::expr getTypeConstraints(const Function &f) const override;
  std::unique_ptr<Instr> dup(Function &f,
                             const std::string &suffix) const override;
};

class ARMIntrinScalarBinOp final : public Instr {
public:
  enum Op {
#define PROCESS(NAME, RETBITS, ABITS, BBITS) NAME,
#include "arm_intrinsics_scalar_binop.inc"
#undef PROCESS
  };

private:
  Value *a, *b;
  Op op;

public:
  ARMIntrinScalarBinOp(Type &type, std::string &&name, Value &a, Value &b, Op op)
      : Instr(type, std::move(name)), a(&a), b(&b), op(op) {}

  std::vector<Value *> operands() const override;
  bool propagatesPoison() const override;
  bool hasSideEffects() const override;
  void rauw(const Value &what, Value &with) override;
  void print(std::ostream &os) const override;
  StateValue toSMT(State &s) const override;
  smt::expr getTypeConstraints(const Function &f) const override;
  std::unique_ptr<Instr> dup(Function &f,
                             const std::string &suffix) const override;
};

class ARMIntrinUnaryReductionOp final : public Instr {
public:
  enum Op {
#define PROCESS(NAME, RETBITS, LANES, ELEM_BITS) NAME,
#include "arm_intrinsics_unary_reduction.inc"
#undef PROCESS
  };

private:
  Value *a;
  Op op;

public:
  ARMIntrinUnaryReductionOp(Type &type, std::string &&name, Value &a, Op op)
      : Instr(type, std::move(name)), a(&a), op(op) {}

  std::vector<Value *> operands() const override;
  bool propagatesPoison() const override;
  bool hasSideEffects() const override;
  void rauw(const Value &what, Value &with) override;
  void print(std::ostream &os) const override;
  StateValue toSMT(State &s) const override;
  smt::expr getTypeConstraints(const Function &f) const override;
  std::unique_ptr<Instr> dup(Function &f,
                             const std::string &suffix) const override;
};


} // namespace IR