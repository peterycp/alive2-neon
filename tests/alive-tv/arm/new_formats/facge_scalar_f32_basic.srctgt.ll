declare i32 @llvm.aarch64.neon.facge.i32.f32(float, float) nofree willreturn memory(none)

define i32 @src() {
entry:
  %r = call i32 @llvm.aarch64.neon.facge.i32.f32(float -3.000000, float 2.000000)
  ret i32 %r
}

define i32 @tgt() {
entry:
  ret i32 -1
}
