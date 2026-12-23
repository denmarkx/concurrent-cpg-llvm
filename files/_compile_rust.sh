rustc --emit=llvm-ir $1.rs -Copt-level=0 -Cdebuginfo=2 -Cpanic=abort -C symbol-mangling-version=v0 -o $1.ll  
opt -S --passes="sroa,loop-simplify" $1.ll -o $1.ll
