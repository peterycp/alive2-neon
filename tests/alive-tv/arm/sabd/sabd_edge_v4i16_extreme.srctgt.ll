declare <4 x i16> @llvm.aarch64.neon.sabd.v4i16(<4 x i16>, <4 x i16>) nofree willreturn memory(none)

define <4 x i16> @src() {
entry:
  %r = call <4 x i16> @llvm.aarch64.neon.sabd.v4i16(
    <4 x i16> <i16 -32768, i16 32767, i16 -32768, i16 0>,
    <4 x i16> <i16 32767, i16 -32768, i16 0, i16 -32768>)
  ret <4 x i16> %r
}

define <4 x i16> @tgt() {
entry:
  ret <4 x i16> <i16 65535, i16 65535, i16 32768, i16 32768>
}
