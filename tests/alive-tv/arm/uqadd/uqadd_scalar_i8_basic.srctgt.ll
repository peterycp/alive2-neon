declare i8 @llvm.aarch64.neon.uqadd.i8(i8, i8) nofree willreturn memory(none)

define i8 @src() {
entry:
  %r = call i8 @llvm.aarch64.neon.uqadd.i8(i8 250, i8 10)
  ret i8 %r
}
define i8 @tgt() {
entry:
  ret i8 255
}
