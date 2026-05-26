declare <2 x i32> @llvm.aarch64.neon.sabd.v2i32(<2 x i32>, <2 x i32>) nofree willreturn memory(none)

define <2 x i32> @src() {
entry:
  %r = call <2 x i32> @llvm.aarch64.neon.sabd.v2i32(
    <2 x i32> <i32 100000, i32 -100000>,
    <2 x i32> <i32 -50000, i32 50000>)
  ret <2 x i32> %r
}

define <2 x i32> @tgt() {
entry:
  ret <2 x i32> <i32 150000, i32 150000>
}
