declare float @llvm.aarch64.neon.fminnmv.v4f32(<4 x float>) nofree willreturn memory(none)

define float @src() {
entry:
  %r = call float @llvm.aarch64.neon.fminnmv.v4f32(
    <4 x float> <float 1.000000e+00, float 9.000000e+00, float -2.000000e+00, float 4.000000e+00>
  ) nofree willreturn memory(none)
  ret float %r
}

define float @tgt() {
entry:
  ret float -2.000000e+00
}
