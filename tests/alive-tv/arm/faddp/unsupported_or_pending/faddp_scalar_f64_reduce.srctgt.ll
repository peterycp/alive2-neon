declare double @llvm.aarch64.neon.faddp.v2f64(<2 x double>) nofree willreturn memory(none)

define double @src() {
entry:
  %r = call double @llvm.aarch64.neon.faddp.v2f64(<2 x double> <double 1.500000, double 2.500000>)
  ret double %r
}

define double @tgt() {
entry:
  ret double 4.000000
}
