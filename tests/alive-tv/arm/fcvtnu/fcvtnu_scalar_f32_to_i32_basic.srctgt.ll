declare i32 @llvm.aarch64.neon.fcvtnu.i32.f32(float) nofree willreturn memory(none)

define i32 @src() {
entry:
  %r = call i32 @llvm.aarch64.neon.fcvtnu.i32.f32(float 2.500000)
  ret i32 %r
}

define i32 @tgt() {
entry:
  ret i32 2
}
