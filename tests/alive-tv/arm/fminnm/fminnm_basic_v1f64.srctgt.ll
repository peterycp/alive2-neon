declare <1 x double> @llvm.aarch64.neon.fminnm.v1f64(<1 x double>, <1 x double>) nofree willreturn memory(none)

define <1 x double> @src() {
entry:
  %r = call <1 x double> @llvm.aarch64.neon.fminnm.v1f64(
    <1 x double> <double -3.000000>,
    <1 x double> <double 2.000000>)
  ret <1 x double> %r
}

define <1 x double> @tgt() {
entry:
  ret <1 x double> <double -3.000000>
}
