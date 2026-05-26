declare <8 x half> @llvm.aarch64.neon.fmaxnmp.v8f16(<8 x half>, <8 x half>) nofree willreturn memory(none)

define <8 x half> @src() {
entry:
  %r = call <8 x half> @llvm.aarch64.neon.fmaxnmp.v8f16(
    <8 x half> <half 0xH3C00, half 0xH4000, half 0xHBC00, half 0xHC000, half 0xH4200, half 0xH3C00, half 0xHC200, half 0xHBC00>,
    <8 x half> <half 0xH4000, half 0xH4000, half 0xHC000, half 0xHC000, half 0xH3C00, half 0xH3C00, half 0xHBC00, half 0xHBC00>)
  ret <8 x half> %r
}

define <8 x half> @tgt() {
entry:
  ret <8 x half> <half 0xH4000, half 0xHBC00, half 0xH4200, half 0xHBC00, half 0xH4000, half 0xHC000, half 0xH3C00, half 0xHBC00>
}
