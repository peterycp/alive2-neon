target triple = "aarch64-unknown-linux-gnu"

define <4 x float> @src() {
entry:
  %r = call <4 x float> @llvm.aarch64.neon.fminnm.v4f32(
    <4 x float> <float 1.000000e+00, float 9.000000e+00, float -2.000000e+00, float 4.000000e+00>,
    <4 x float> <float 7.000000e+00, float 2.000000e+00, float -5.000000e+00, float 8.000000e+00>)
  ret <4 x float> %r
}

define <4 x float> @tgt() {
entry:
  ret <4 x float> <float 7.000000e+00, float 9.000000e+00, float -2.000000e+00, float 8.000000e+00>
}

declare <4 x float> @llvm.aarch64.neon.fminnm.v4f32(<4 x float>, <4 x float>)

; ERROR: Value mismatch
