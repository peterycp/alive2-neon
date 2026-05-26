declare <4 x i32> @llvm.aarch64.neon.sabd.v4i32(<4 x i32>, <4 x i32>) nofree willreturn memory(none)

define <4 x i32> @src() {
entry:
  %r = call <4 x i32> @llvm.aarch64.neon.sabd.v4i32(
    <4 x i32> <i32 100000, i32 -100000, i32 0, i32 -1>,
    <4 x i32> <i32 -50000, i32 50000, i32 0, i32 1>)
  ret <4 x i32> %r
}

define <4 x i32> @tgt() {
entry:
  ret <4 x i32> <i32 150000, i32 150000, i32 0, i32 2>
}
