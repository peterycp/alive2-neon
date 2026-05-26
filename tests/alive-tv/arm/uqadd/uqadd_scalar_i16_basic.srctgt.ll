declare i16 @llvm.aarch64.neon.uqadd.i16(i16, i16) nofree willreturn memory(none)

define i16 @src() {
entry:
  %r = call i16 @llvm.aarch64.neon.uqadd.i16(i16 65530, i16 10)
  ret i16 %r
}
define i16 @tgt() {
entry:
  ret i16 65535
}
