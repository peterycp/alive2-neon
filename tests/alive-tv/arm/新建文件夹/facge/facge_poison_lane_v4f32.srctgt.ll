target triple = "aarch64-unknown-linux-gnu"

define <4 x i32> @src() {
entry:
  %r = call <4 x i32> @llvm.aarch64.neon.facge.v4i32.v4f32(
    <4 x float> <float poison, float 1.000000e+00, float -2.000000e+00, float 4.000000e+00>,
    <4 x float> <float 4.200000e+01, float -3.000000e+00, float 2.000000e+00, float -5.000000e+00>)
  ret <4 x i32> %r
}

define <4 x i32> @tgt() {
entry:
  ret <4 x i32> <i32 poison, i32 0, i32 -1, i32 0>
}

declare <4 x i32> @llvm.aarch64.neon.facge.v4i32.v4f32(<4 x float>, <4 x float>)
