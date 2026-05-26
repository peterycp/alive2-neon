declare i32 @llvm.aarch64.neon.uqsub.i32(i32, i32) nofree willreturn memory(none)

define i32 @src() {
entry:
  %r = call i32 @llvm.aarch64.neon.uqsub.i32(i32 1000, i32 300)
  ret i32 %r
}
define i32 @tgt() {
entry:
  ret i32 700
}
