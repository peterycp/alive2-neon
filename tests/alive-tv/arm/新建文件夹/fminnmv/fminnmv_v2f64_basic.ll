declare double @llvm.aarch64.neon.fminnmv.v2f64(<2 x double>) nofree willreturn memory(none)

define double @src() {
entry:
  %r = call double @llvm.aarch64.neon.fminnmv.v2f64(
    <2 x double> <double -3.000000e+00, double 4.000000e+00>
  ) nofree willreturn memory(none)
  ret double %r
}

define double @tgt() {
entry:
  ret double -3.000000e+00
}
