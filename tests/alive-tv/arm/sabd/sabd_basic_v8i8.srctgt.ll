declare <8 x i8> @llvm.aarch64.neon.sabd.v8i8(<8 x i8>, <8 x i8>) nofree willreturn memory(none)

define <8 x i8> @src() {
entry:
  %r = call <8 x i8> @llvm.aarch64.neon.sabd.v8i8(
    <8 x i8> <i8 1, i8 9, i8 -2, i8 4, i8 -5, i8 7, i8 -8, i8 0>,
    <8 x i8> <i8 7, i8 2, i8 -5, i8 8, i8 3, i8 -1, i8 -8, i8 0>)
  ret <8 x i8> %r
}

define <8 x i8> @tgt() {
entry:
  ret <8 x i8> <i8 6, i8 7, i8 3, i8 4, i8 8, i8 8, i8 0, i8 0>
}
