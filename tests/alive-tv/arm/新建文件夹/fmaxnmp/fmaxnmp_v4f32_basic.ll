declare <4 x float> @llvm.aarch64.neon.fmaxnmp.v4f32(<4 x float>, <4 x float>) nofree willreturn memory(none)

define <4 x float> @src() {
entry:
  %r = call <4 x float> @llvm.aarch64.neon.fmaxnmp.v4f32(
    <4 x float> <float 1.000000e+00, float 9.000000e+00, float 5.000000e+00, float 4.000000e+00>,
    <4 x float> <float 7.000000e+00, float 2.000000e+00, float 0.000000e+00, float 8.000000e+00>
  ) nofree willreturn memory(none)
  ret <4 x float> %r
}

define <4 x float> @tgt() {
entry:
  ret <4 x float> <float 9.000000e+00, float 5.000000e+00, float 7.000000e+00, float 8.000000e+00>
}
