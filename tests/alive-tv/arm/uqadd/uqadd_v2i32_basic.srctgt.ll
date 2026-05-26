declare <2 x i32> @llvm.aarch64.neon.uqadd.v2i32(<2 x i32>, <2 x i32>) nofree willreturn memory(none)

define <2 x i32> @src() {
entry:
  %r = call <2 x i32> @llvm.aarch64.neon.uqadd.v2i32(
    <2 x i32> <i32 100, i32 4294967290>,
    <2 x i32> <i32 200, i32 10>)
  ret <2 x i32> %r
}
define <2 x i32> @tgt() {
entry:
  ret <2 x i32> <i32 300, i32 4294967295>
}
