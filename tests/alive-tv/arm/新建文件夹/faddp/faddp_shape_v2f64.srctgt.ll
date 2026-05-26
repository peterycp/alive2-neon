target triple = "aarch64-unknown-linux-gnu"

define <2 x double> @src() {
entry:
  %r = call <2 x double> @llvm.aarch64.neon.faddp.v2f64(
    <2 x double> <double 1.500000e+00, double -2.500000e+00>,
    <2 x double> <double 1.000000e+01, double 3.000000e+00>)
  ret <2 x double> %r
}

define <2 x double> @tgt() {
entry:
  ret <2 x double> <double -1.000000e+00, double 1.300000e+01>
}

declare <2 x double> @llvm.aarch64.neon.faddp.v2f64(<2 x double>, <2 x double>)
