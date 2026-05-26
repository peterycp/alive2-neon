declare <8 x i8> @llvm.aarch64.neon.sabd.v8i8(<8 x i8>, <8 x i8>) nofree willreturn memory(none)

define <8 x i8> @src() {
entry:
  %r = call <8 x i8> @llvm.aarch64.neon.sabd.v8i8(
    <8 x i8> <i8 -128, i8 127, i8 -128, i8 0, i8 -1, i8 1, i8 -100, i8 100>,
    <8 x i8> <i8 127, i8 -128, i8 0, i8 -128, i8 1, i8 -1, i8 100, i8 -100>)
  ret <8 x i8> %r
}

define <8 x i8> @tgt() {
entry:
  ret <8 x i8> <i8 255, i8 255, i8 128, i8 128, i8 2, i8 2, i8 200, i8 200>
}
