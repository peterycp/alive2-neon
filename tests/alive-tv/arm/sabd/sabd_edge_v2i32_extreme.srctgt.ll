declare <2 x i32> @llvm.aarch64.neon.sabd.v2i32(<2 x i32>, <2 x i32>) nofree willreturn memory(none)

define <2 x i32> @src() {
entry:
  %r = call <2 x i32> @llvm.aarch64.neon.sabd.v2i32(
    <2 x i32> <i32 -2147483648, i32 2147483647>,
    <2 x i32> <i32 2147483647, i32 -2147483648>)
  ret <2 x i32> %r
}

define <2 x i32> @tgt() {
entry:
  ret <2 x i32> <i32 4294967295, i32 4294967295>
}
