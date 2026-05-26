declare <4 x float> @llvm.aarch64.neon.fmulx.v4f32(<4 x float>, <4 x float>) nofree willreturn memory(none)

define <4 x float> @src() {
entry:
  %r = call <4 x float> @llvm.aarch64.neon.fmulx.v4f32(
    <4 x float> <float 0.500000, float -2.000000, float 3.000000, float -4.000000>,
    <4 x float> <float 2.000000, float 3.000000, float -2.000000, float -0.500000>)
  ret <4 x float> %r
}

define <4 x float> @tgt() {
entry:
  ret <4 x float> <float 1.000000, float -6.000000, float -6.000000, float 2.000000>
}
