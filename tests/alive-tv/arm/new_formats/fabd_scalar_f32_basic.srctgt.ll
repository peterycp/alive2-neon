declare float @llvm.aarch64.sisd.fabd.f32(float, float) nofree willreturn memory(none)

define float @src() {
entry:
  %r = call float @llvm.aarch64.sisd.fabd.f32(float -2.000000, float 1.000000)
  ret float %r
}

define float @tgt() {
entry:
  ret float 3.000000
}
