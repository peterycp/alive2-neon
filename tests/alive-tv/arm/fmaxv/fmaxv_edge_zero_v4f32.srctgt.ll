declare float @llvm.aarch64.neon.fmaxv.v4f32(<4 x float>) nofree willreturn memory(none)

define float @src() {
entry:
  %r = call float @llvm.aarch64.neon.fmaxv.v4f32(
    <4 x float> <float -0.000000, float -0.000000, float 0.000000, float -0.000000>)
  ret float %r
}

define float @tgt() {
entry:
  ret float 0.000000
}
