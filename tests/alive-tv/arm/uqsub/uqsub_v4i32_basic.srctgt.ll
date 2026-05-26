declare <4 x i32> @llvm.aarch64.neon.uqsub.v4i32(<4 x i32>, <4 x i32>) nofree willreturn memory(none)

define <4 x i32> @src() {
entry:
  %r = call <4 x i32> @llvm.aarch64.neon.uqsub.v4i32(
    <4 x i32> <i32 0, i32 1, i32 4000000000, i32 4294967295>,
    <4 x i32> <i32 0, i32 2, i32 400000000, i32 1>)
  ret <4 x i32> %r
}
define <4 x i32> @tgt() {
entry:
  ret <4 x i32> <i32 0, i32 0, i32 3600000000, i32 4294967294>
}
