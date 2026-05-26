declare <4 x float> @llvm.aarch64.neon.frint64x.v4f32(<4 x float>) nofree willreturn memory(none)

define <4 x float> @src() {
entry:
  %r = call <4 x float> @llvm.aarch64.neon.frint64x.v4f32(
    <4 x float> <float 1.000000, float -2.000000, float 0.000000, float -0.000000>)
  ret <4 x float> %r
}

define <4 x float> @tgt() {
entry:
  ret <4 x float> <float 1.000000, float -2.000000, float 0.000000, float -0.000000>
}
