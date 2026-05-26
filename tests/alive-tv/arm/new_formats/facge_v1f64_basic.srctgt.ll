declare <1 x i64> @llvm.aarch64.neon.facge.v1f64(<1 x double>, <1 x double>) nofree willreturn memory(none)

define <1 x i64> @src() {
entry:
  %r = call <1 x i64> @llvm.aarch64.neon.facge.v1f64(
    <1 x double> <double -3.000000>,
    <1 x double> <double 2.000000>)
  ret <1 x i64> %r
}

define <1 x i64> @tgt() {
entry:
  ret <1 x i64> <i64 -1>
}
