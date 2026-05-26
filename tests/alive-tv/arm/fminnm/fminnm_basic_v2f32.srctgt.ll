declare <2 x float> @llvm.aarch64.neon.fminnm.v2f32(<2 x float>, <2 x float>) nofree willreturn memory(none)

define <2 x float> @src() {
entry:
  %r = call <2 x float> @llvm.aarch64.neon.fminnm.v2f32(
    <2 x float> <float -3.000000, float 1.000000>,
    <2 x float> <float 2.000000, float 5.000000>)
  ret <2 x float> %r
}

define <2 x float> @tgt() {
entry:
  ret <2 x float> <float -3.000000, float 1.000000>
}
