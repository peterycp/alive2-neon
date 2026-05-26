declare float @llvm.aarch64.neon.fminnmv.v4f32(<4 x float>) nofree willreturn memory(none)

define float @src() {
entry:
  %r = call float @llvm.aarch64.neon.fminnmv.v4f32(
    <4 x float> <float 0x7FF8000000000000, float 1.000000, float 9.000000, float -2.000000>)
  ret float %r
}

define float @tgt() {
entry:
  ret float -2.000000
}
