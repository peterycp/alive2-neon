declare <2 x double> @llvm.aarch64.neon.fmulx.v2f64(<2 x double>, <2 x double>) nofree willreturn memory(none)

define <2 x double> @src() {
entry:
  %r = call <2 x double> @llvm.aarch64.neon.fmulx.v2f64(
    <2 x double> <double 2.000000e+00, double -3.000000e+00>,
    <2 x double> <double 4.000000e+00, double 5.000000e+00>
  ) nofree willreturn memory(none)
  ret <2 x double> %r
}

define <2 x double> @tgt() {
entry:
  ret <2 x double> <double 8.000000e+00, double -1.500000e+01>
}
