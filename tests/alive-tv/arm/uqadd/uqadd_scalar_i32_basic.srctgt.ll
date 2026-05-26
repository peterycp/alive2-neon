declare i32 @llvm.aarch64.neon.uqadd.i32(i32, i32) nofree willreturn memory(none)

define i32 @src() {
entry:
  %r = call i32 @llvm.aarch64.neon.uqadd.i32(i32 4294967290, i32 10)
  ret i32 %r
}
define i32 @tgt() {
entry:
  ret i32 4294967295
}
