declare double @llvm.aarch64.neon.fminnmv.v2f64(<2 x double>) nofree willreturn memory(none)

define double @src() {
entry:
  %r = call double @llvm.aarch64.neon.fminnmv.v2f64(<2 x double> <double -3.000000, double 2.000000>)
  ret double %r
}

define double @tgt() {
entry:
  ret double -3.000000
}
