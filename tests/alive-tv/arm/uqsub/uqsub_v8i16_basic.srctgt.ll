declare <8 x i16> @llvm.aarch64.neon.uqsub.v8i16(<8 x i16>, <8 x i16>) nofree willreturn memory(none)

define <8 x i16> @src() {
entry:
  %r = call <8 x i16> @llvm.aarch64.neon.uqsub.v8i16(
    <8 x i16> <i16 0, i16 1, i16 100, i16 30000, i16 40000, i16 50000, i16 65534, i16 65535>,
    <8 x i16> <i16 0, i16 2, i16 200, i16 10000, i16 40000, i16 60000, i16 2, i16 1>)
  ret <8 x i16> %r
}
define <8 x i16> @tgt() {
entry:
  ret <8 x i16> <i16 0, i16 0, i16 0, i16 20000, i16 0, i16 0, i16 65532, i16 65534>
}
