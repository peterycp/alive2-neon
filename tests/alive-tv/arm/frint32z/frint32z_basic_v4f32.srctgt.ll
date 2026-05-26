declare <4 x float> @llvm.aarch64.neon.frint32z.v4f32(<4 x float>) nofree willreturn memory(none)

define <4 x float> @src() {
entry:
  %r = call <4 x float> @llvm.aarch64.neon.frint32z.v4f32(
    <4 x float> <float 1.500000, float -2.500000, float 0.500000, float -0.500000>)
  ret <4 x float> %r
}

define <4 x float> @tgt() {
entry:
  ret <4 x float> <float 1.000000, float -2.000000, float 0.000000, float -0.000000>
}
