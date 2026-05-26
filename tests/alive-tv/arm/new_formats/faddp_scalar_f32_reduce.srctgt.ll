declare float @llvm.aarch64.neon.faddp.v2f32(<2 x float>) nofree willreturn memory(none)

define float @src() {
entry:
  %r = call float @llvm.aarch64.neon.faddp.v2f32(<2 x float> <float 1.500000, float 2.500000>)
  ret float %r
}

define float @tgt() {
entry:
  ret float 4.000000
}
