declare <2 x double> @llvm.aarch64.neon.fminnmp.v2f64(<2 x double>, <2 x double>) nofree willreturn memory(none)

define <2 x double> @src() {
entry:
  %r = call <2 x double> @llvm.aarch64.neon.fminnmp.v2f64(
    <2 x double> <double 1.000000, double -2.000000>,
    <2 x double> <double 3.000000, double -4.000000>)
  ret <2 x double> %r
}

define <2 x double> @tgt() {
entry:
  ret <2 x double> <double -2.000000, double -4.000000>
}
