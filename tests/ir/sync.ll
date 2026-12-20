@m = global [40 x i8] zeroinitializer
@x = global i32 0

declare i32 @pthread_mutex_lock(ptr)
declare i32 @pthread_mutex_unlock(ptr)
declare i32 @pthread_create(ptr, ptr, ptr, ptr)
declare i32 @pthread_join(i64, ptr)

define i32 @lock_w(ptr %mtx) {
    %r = call i32 @pthread_mutex_lock(ptr %mtx)
    ret i32 %r
}

define ptr @worker(ptr %data) {
    ret ptr null
}

define i32 @main() {
    %t = alloca i64

    %l1 = call i32 @pthread_mutex_lock(ptr @m)
    store i32 1, ptr @x, align 4
    %u1 = call i32 @pthread_mutex_unlock(ptr @m)

    %l2 = call i32 @lock_w(ptr @m)
    store i32 2, ptr @x, align 4
    %u2 = call i32 @pthread_mutex_unlock(ptr @m)

    %c = call i32 @pthread_create(ptr %t, ptr null, ptr @worker, ptr null)
    
    %handle = load i64, ptr %t
    %j = call i32 @pthread_join(i64 %handle, ptr null)

    ret i32 0
}