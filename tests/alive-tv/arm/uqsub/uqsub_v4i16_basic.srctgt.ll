declare <4 x i16> @llvm.aarch64.neon.uqsub.v4i16(<4 x i16>, <4 x i16>) nofree willreturn memory(none)

define <4 x i16> @src() {
entry:
  %r = call <4 x i16> @llvm.aarch64.neon.uqsub.v4i16(
    <4 x i16> <i16 1, i16 1000, i16 65535, i16 40000>,
    <4 x i16> <i16 2, i16 200, i16 10, i16 50000>)
  ret <4 x i16> %r
}
define <4 x i16> @tgt() {
entry:
  ret <4 x i16> <i16 0, i16 800, i16 65525, i16 0>
}
