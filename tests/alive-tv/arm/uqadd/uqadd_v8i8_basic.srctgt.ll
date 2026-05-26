declare <8 x i8> @llvm.aarch64.neon.uqadd.v8i8(<8 x i8>, <8 x i8>) nofree willreturn memory(none)

define <8 x i8> @src() {
entry:
  %r = call <8 x i8> @llvm.aarch64.neon.uqadd.v8i8(
    <8 x i8> <i8 1, i8 10, i8 250, i8 255, i8 100, i8 200, i8 0, i8 128>,
    <8 x i8> <i8 2, i8 20, i8 10, i8 1, i8 155, i8 100, i8 0, i8 127>)
  ret <8 x i8> %r
}
define <8 x i8> @tgt() {
entry:
  ret <8 x i8> <i8 3, i8 30, i8 255, i8 255, i8 255, i8 255, i8 0, i8 255>
}
