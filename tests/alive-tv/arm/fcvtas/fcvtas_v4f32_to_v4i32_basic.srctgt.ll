declare <4 x i32> @llvm.aarch64.neon.fcvtas.v4i32.v4f32(<4 x float>) nofree willreturn memory(none)

define <4 x i32> @src() {
entry:
  %r = call <4 x i32> @llvm.aarch64.neon.fcvtas.v4i32.v4f32(
    <4 x float> <float 1.500000, float -1.500000, float 2.500000, float -2.500000>)
  ret <4 x i32> %r
}

define <4 x i32> @tgt() {
entry:
  ret <4 x i32> <i32 2, i32 -2, i32 3, i32 -3>
}
