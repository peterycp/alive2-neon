declare i64 @llvm.aarch64.neon.uqsub.i64(i64, i64) nofree willreturn memory(none)

define i64 @src() {
entry:
  %r = call i64 @llvm.aarch64.neon.uqsub.i64(i64 3, i64 10)
  ret i64 %r
}
define i64 @tgt() {
entry:
  ret i64 0
}
