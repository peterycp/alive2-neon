declare double @llvm.aarch64.neon.frsqrts.f64(double, double) nofree willreturn memory(none)

define double @src() {
entry:
  %r = call double @llvm.aarch64.neon.frsqrts.f64(double 0.500000, double 2.000000)
  ret double %r
}

define double @tgt() {
entry:
  ret double 1.000000
}
