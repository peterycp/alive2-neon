target triple = "aarch64-unknown-linux-gnu"

define <2 x i64> @src() {
entry:
  %r = call <2 x i64> @llvm.aarch64.neon.facge.v2i64.v2f64(
    <2 x double> <double -3.000000e+00, double 4.000000e+00>,
    <2 x double> <double 3.000000e+00, double -5.000000e+00>)
  ret <2 x i64> %r
}

define <2 x i64> @tgt() {
entry:
  ret <2 x i64> <i64 -1, i64 0>
}

declare <2 x i64> @llvm.aarch64.neon.facge.v2i64.v2f64(<2 x double>, <2 x double>)
