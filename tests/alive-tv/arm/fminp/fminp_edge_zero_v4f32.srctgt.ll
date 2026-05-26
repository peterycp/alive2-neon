declare <4 x float> @llvm.aarch64.neon.fminp.v4f32(<4 x float>, <4 x float>) nofree willreturn memory(none)

define <4 x float> @src() {
entry:
  %r = call <4 x float> @llvm.aarch64.neon.fminp.v4f32(
    <4 x float> <float 0.000000, float -0.000000, float -0.000000, float 0.000000>,
    <4 x float> <float -0.000000, float 0.000000, float -0.000000, float 0.000000>)
  ret <4 x float> %r
}

define <4 x float> @tgt() {
entry:
  ret <4 x float> <float -0.000000, float -0.000000, float -0.000000, float -0.000000>
}
