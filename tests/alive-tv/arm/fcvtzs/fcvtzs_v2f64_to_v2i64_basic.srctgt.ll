declare <2 x i64> @llvm.aarch64.neon.fcvtzs.v2i64.v2f64(<2 x double>) nofree willreturn memory(none)

define <2 x i64> @src() {
entry:
  %r = call <2 x i64> @llvm.aarch64.neon.fcvtzs.v2i64.v2f64(
    <2 x double> <double 1.500000, double -1.500000>)
  ret <2 x i64> %r
}

define <2 x i64> @tgt() {
entry:
  ret <2 x i64> <i64 1, i64 -1>
}
