target triple = "aarch64-unknown-linux-gnu"

define float @src() {
entry:
  %r = call float @llvm.aarch64.neon.fmaxv.f32.v4f32(
    <4 x float> <float 1.000000e+00, float 9.000000e+00, float -2.000000e+00, float 4.000000e+00>)
  ret float %r
}

define float @tgt() {
entry:
  ret float -2.000000e+00
}

declare float @llvm.aarch64.neon.fmaxv.f32.v4f32(<4 x float>)

; ERROR: Value mismatch
