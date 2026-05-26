declare i16 @llvm.aarch64.neon.uqsub.i16(i16, i16) nofree willreturn memory(none)

define i16 @src() {
entry:
  %r = call i16 @llvm.aarch64.neon.uqsub.i16(i16 100, i16 1000)
  ret i16 %r
}
define i16 @tgt() {
entry:
  ret i16 0
}
