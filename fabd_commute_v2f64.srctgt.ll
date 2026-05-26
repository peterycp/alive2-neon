target triple = "aarch64-unknown-linux-gnu"

define <2 x double> @src() {
entry:
  %r = call <2 x double> @llvm.aarch64.neon.fabd.v2f64(
    <2 x double> <double 1.000000e+01, double -3.000000e+00>,
    <2 x double> <double 4.000000e+00, double -1.000000e+00>)
  ret <2 x double> %r
}

define <2 x double> @tgt() {
entry:
  ret <2 x double> <double 6.000000e+00, double 2.000000e+00>
}

declare <2 x double> @llvm.aarch64.neon.fabd.v2f64(<2 x double>, <2 x double>)
