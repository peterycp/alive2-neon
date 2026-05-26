declare double @llvm.aarch64.sisd.fabd.f64(double, double) nofree willreturn memory(none)

define double @src() {
entry:
  %r = call double @llvm.aarch64.sisd.fabd.f64(double -2.000000, double 1.000000)
  ret double %r
}

define double @tgt() {
entry:
  ret double 3.000000
}
