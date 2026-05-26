declare <1 x i64> @llvm.aarch64.neon.uqadd.v1i64(<1 x i64>, <1 x i64>) nofree willreturn memory(none)

define <1 x i64> @src() {
entry:
  %r = call <1 x i64> @llvm.aarch64.neon.uqadd.v1i64(
    <1 x i64> <i64 18446744073709551610>,
    <1 x i64> <i64 10>)
  ret <1 x i64> %r
}
define <1 x i64> @tgt() {
entry:
  ret <1 x i64> <i64 -1>
}
