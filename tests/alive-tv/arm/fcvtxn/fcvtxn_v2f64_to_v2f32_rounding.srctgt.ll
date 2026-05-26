declare <2 x float> @llvm.aarch64.neon.fcvtxn.v2f32.v2f64(<2 x double>) nofree willreturn memory(none)

define <2 x float> @src() {
entry:
  %r = call <2 x float> @llvm.aarch64.neon.fcvtxn.v2f32.v2f64(
    <2 x double> <double 1.100000, double -1.100000>)
  ret <2 x float> %r
}

define <2 x float> @tgt() {
entry:
  %r = fptrunc <2 x double> <double 1.100000, double -1.100000> to <2 x float>
  ret <2 x float> %r
}
