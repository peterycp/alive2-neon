declare <4 x half> @llvm.aarch64.neon.fmaxnmp.v4f16(<4 x half>, <4 x half>) nofree willreturn memory(none)

define <4 x half> @src() {
entry:
  %r = call <4 x half> @llvm.aarch64.neon.fmaxnmp.v4f16(
    <4 x half> <half 0xH3C00, half 0xH4000, half 0xHBC00, half 0xHC000>,
    <4 x half> <half 0xH3C00, half 0xH3C00, half 0xHBC00, half 0xHBC00>)
  ret <4 x half> %r
}

define <4 x half> @tgt() {
entry:
  ret <4 x half> <half 0xH4000, half 0xHBC00, half 0xH3C00, half 0xHBC00>
}
