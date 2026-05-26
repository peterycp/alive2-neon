declare <2 x double> @llvm.aarch64.neon.frsqrts.v2f64(<2 x double>, <2 x double>) nofree willreturn memory(none)

define <2 x double> @src() {
entry:
  %r = call <2 x double> @llvm.aarch64.neon.frsqrts.v2f64(
    <2 x double> <double 2.000000e+00, double 4.000000e+00>,
    <2 x double> <double 5.000000e-01, double 2.500000e-01>
  ) nofree willreturn memory(none)
  ret <2 x double> %r
}

define <2 x double> @tgt() {
entry:
  ret <2 x double> <double 1.000000e+00, double 1.000000e+00>
}
