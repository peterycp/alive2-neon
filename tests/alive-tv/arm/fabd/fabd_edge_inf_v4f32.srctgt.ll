declare <4 x float> @llvm.aarch64.neon.fabd.v4f32(<4 x float>, <4 x float>) nofree willreturn memory(none)

define <4 x float> @src() {
entry:
  %r = call <4 x float> @llvm.aarch64.neon.fabd.v4f32(
    <4 x float> <float 0x7FF0000000000000, float 0xFFF0000000000000, float 1.000000, float -1.000000>,
    <4 x float> <float 1.000000, float -1.000000, float 0x7FF0000000000000, float 0xFFF0000000000000>)
  ret <4 x float> %r
}

define <4 x float> @tgt() {
entry:
  ret <4 x float> <float 0x7FF0000000000000, float 0x7FF0000000000000, float 0x7FF0000000000000, float 0x7FF0000000000000>
}
