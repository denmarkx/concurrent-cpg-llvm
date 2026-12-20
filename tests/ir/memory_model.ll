@x = global i32 0

declare i32 @pthread_create(ptr, ptr, ptr, ptr)
declare i32 @pthread_join(i64, ptr)

define ptr @worker(ptr %data) {
    %v = load i32, ptr @x
    store i32 2, ptr @x
    ret ptr null
}

define i32 @main() {
    %t = alloca i64
    store i32 1, ptr @x, align 4

    %c = call i32 @pthread_create(ptr %t, ptr null, ptr @worker, ptr null)
    store i32 3, ptr @x

    %handle = load i64, ptr %t
    %j = call i32 @pthread_join(i64 %handle, ptr null)
    %r = load i32, ptr @x

    ret i32 0
}