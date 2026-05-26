target triple = "aarch64-unknown-linux-gnu"

define <4 x i32> @src() {
entry:
  %r = call <4 x i32> @llvm.aarch64.neon.sabd.v4i32(
    <4 x i32> <i32 1, i32 9, i32 -2, i32 4>,
    <4 x i32> <i32 7, i32 2, i32 -5, i32 8>)
  ret <4 x i32> %r
}

define <4 x i32> @tgt() {
entry:
  ret <4 x i32> <i32 -6, i32 7, i32 3, i32 -4>
}

declare <4 x i32> @llvm.aarch64.neon.sabd.v4i32(<4 x i32>, <4 x i32>)

; ERROR: Value mismatch
