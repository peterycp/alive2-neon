declare i64 @llvm.aarch64.neon.uqadd.i64(i64, i64) nofree willreturn memory(none)

define i64 @src() {
entry:
  %r = call i64 @llvm.aarch64.neon.uqadd.i64(i64 18446744073709551610, i64 10)
  ret i64 %r
}
define i64 @tgt() {
entry:
  ret i64 -1
}
