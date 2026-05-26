target triple = "aarch64-unknown-linux-gnu"

define double @src() {
entry:
  %r = call double @llvm.aarch64.neon.fminv.f64.v2f64(
    <2 x double> <double -3.000000e+00, double 4.000000e+00>)
  ret double %r
}

define double @tgt() {
entry:
  ret double -3.000000e+00
}

declare double @llvm.aarch64.neon.fminv.f64.v2f64(<2 x double>)
