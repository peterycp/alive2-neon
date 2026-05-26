declare <4 x i32> @llvm.aarch64.neon.fcvtzs.v4i32.v4f32(<4 x float>) nofree willreturn memory(none)

define <4 x i32> @src() {
entry:
  %r = call <4 x i32> @llvm.aarch64.neon.fcvtzs.v4i32.v4f32(
    <4 x float> <float 1.000000e+00, float -2.000000e+00, float 3.000000e+00, float -4.000000e+00>
  ) nofree willreturn memory(none)
  ret <4 x i32> %r
}

define <4 x i32> @tgt() {
entry:
  ret <4 x i32> <i32 1, i32 -2, i32 3, i32 -4>
}
