declare <2 x i64> @llvm.aarch64.neon.uqadd.v2i64(<2 x i64>, <2 x i64>) nofree willreturn memory(none)

define <2 x i64> @src() {
entry:
  %r = call <2 x i64> @llvm.aarch64.neon.uqadd.v2i64(
    <2 x i64> <i64 100, i64 18446744073709551610>,
    <2 x i64> <i64 200, i64 10>)
  ret <2 x i64> %r
}
define <2 x i64> @tgt() {
entry:
  ret <2 x i64> <i64 300, i64 -1>
}
