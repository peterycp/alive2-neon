declare <4 x i16> @llvm.aarch64.neon.sabd.v4i16(<4 x i16>, <4 x i16>) nofree willreturn memory(none)

define <4 x i16> @src() {
entry:
  %r = call <4 x i16> @llvm.aarch64.neon.sabd.v4i16(
    <4 x i16> <i16 100, i16 -100, i16 30000, i16 -1234>,
    <4 x i16> <i16 -50, i16 50, i16 20000, i16 -1234>)
  ret <4 x i16> %r
}

define <4 x i16> @tgt() {
entry:
  ret <4 x i16> <i16 150, i16 150, i16 10000, i16 0>
}
