declare i64 @llvm.aarch64.neon.facgt.i64.f64(double, double) nofree willreturn memory(none)

define i64 @src() {
entry:
  %r = call i64 @llvm.aarch64.neon.facgt.i64.f64(double -3.000000, double 3.000000)
  ret i64 %r
}

define i64 @tgt() {
entry:
  ret i64 0
}
