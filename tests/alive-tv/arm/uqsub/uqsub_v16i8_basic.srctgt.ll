declare <16 x i8> @llvm.aarch64.neon.uqsub.v16i8(<16 x i8>, <16 x i8>) nofree willreturn memory(none)

define <16 x i8> @src() {
entry:
  %r = call <16 x i8> @llvm.aarch64.neon.uqsub.v16i8(
    <16 x i8> <i8 0, i8 1, i8 2, i8 10, i8 100, i8 120, i8 127, i8 128, i8 200, i8 240, i8 250, i8 251, i8 252, i8 253, i8 254, i8 255>,
    <16 x i8> <i8 0, i8 2, i8 3, i8 20, i8 100, i8 20, i8 127, i8 129, i8 50, i8 20, i8 10, i8 252, i8 8, i8 254, i8 6, i8 1>)
  ret <16 x i8> %r
}
define <16 x i8> @tgt() {
entry:
  ret <16 x i8> <i8 0, i8 0, i8 0, i8 0, i8 0, i8 100, i8 0, i8 0, i8 150, i8 220, i8 240, i8 0, i8 244, i8 0, i8 248, i8 254>
}
