declare float @llvm.aarch64.neon.fminnmv.v2f32(<2 x float>) nofree willreturn memory(none)

define float @src() {
entry:
  %r = call float @llvm.aarch64.neon.fminnmv.v2f32(<2 x float> <float -3.000000, float 2.000000>)
  ret float %r
}

define float @tgt() {
entry:
  ret float -3.000000
}
