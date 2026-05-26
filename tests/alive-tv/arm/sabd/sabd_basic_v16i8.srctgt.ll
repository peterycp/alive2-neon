declare <16 x i8> @llvm.aarch64.neon.sabd.v16i8(<16 x i8>, <16 x i8>) nofree willreturn memory(none)

define <16 x i8> @src() {
entry:
  %r = call <16 x i8> @llvm.aarch64.neon.sabd.v16i8(
    <16 x i8> <i8 1, i8 9, i8 -2, i8 4, i8 -5, i8 7, i8 -8, i8 0, i8 10, i8 -10, i8 20, i8 -20, i8 30, i8 -30, i8 40, i8 -40>,
    <16 x i8> <i8 7, i8 2, i8 -5, i8 8, i8 3, i8 -1, i8 -8, i8 0, i8 -10, i8 10, i8 -20, i8 20, i8 -30, i8 30, i8 -40, i8 40>)
  ret <16 x i8> %r
}

define <16 x i8> @tgt() {
entry:
  ret <16 x i8> <i8 6, i8 7, i8 3, i8 4, i8 8, i8 8, i8 0, i8 0, i8 20, i8 20, i8 40, i8 40, i8 60, i8 60, i8 80, i8 80>
}
