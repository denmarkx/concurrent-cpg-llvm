declare i32 @pthread_create(ptr, ptr, ptr, ptr)

define ptr @worker(ptr %a) {
  ret ptr null
}

define ptr @looper(ptr %a) {
  ret ptr null
}

define i32 @main() {
entry:
  %t = alloca i64
  %t2 = alloca i64
  %c1 = call i32 @pthread_create(ptr %t, ptr null, ptr @worker, ptr null)
  br label %loop

loop:
  %i = phi i32 [ 0, %entry ], [ %n, %loop ]
  %c2 = call i32 @pthread_create(ptr %t2, ptr null, ptr @looper, ptr null)
  %n = add i32 %i, 1
  %done = icmp eq i32 %n, 4
  br i1 %done, label %exit, label %loop

exit:
  ret i32 0
}
