target triple = "aarch64-unknown-linux-gnu"

define <8 x i16> @src() {
entry:
  %r = call <8 x i16> @llvm.aarch64.neon.sabd.v8i16(
    <8 x i16> <i16 1, i16 9, i16 -2, i16 4, i16 10, i16 -7, i16 3, i16 -1>,
    <8 x i16> <i16 7, i16 2, i16 -5, i16 8, i16 -2, i16 -1, i16 3, i16 5>)
  ret <8 x i16> %r
}

define <8 x i16> @tgt() {
entry:
  ret <8 x i16> <i16 6, i16 7, i16 3, i16 4, i16 12, i16 6, i16 0, i16 6>
}

declare <8 x i16> @llvm.aarch64.neon.sabd.v8i16(<8 x i16>, <8 x i16>)
