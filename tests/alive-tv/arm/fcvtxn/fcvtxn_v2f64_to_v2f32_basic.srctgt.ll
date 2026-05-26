declare <2 x float> @llvm.aarch64.neon.fcvtxn.v2f32.v2f64(<2 x double>) nofree willreturn memory(none)

define <2 x float> @src() {
entry:
  %r = call <2 x float> @llvm.aarch64.neon.fcvtxn.v2f32.v2f64(
    <2 x double> <double 1.000000, double -2.500000>)
  ret <2 x float> %r
}

define <2 x float> @tgt() {
entry:
  ret <2 x float> <float 1.000000, float -2.500000>
}
