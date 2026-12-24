import pathlib, subprocess

def clang(file):
    proc = subprocess.Popen([
        "clang-21",
        "-S",
        "-emit-llvm",
        f"{file.parent}/{file.name}",
        "-o",
        f"{file.parent}/{file.stem}.ll",
        "-O0",
        "-Xclang",
        "-disable-O0-optnone"
    ])
    proc.wait();

    proc = subprocess.Popen([
        "opt",
        "-S",
        "--passes=mem2reg,loop-simplify",
        f"{file.parent}/{file.stem}.ll",
        "-o",
        f"{file.parent}/{file.stem}.ll",
    ])
    proc.wait();

for file in pathlib.Path("win32").rglob("*.c"):
    clang(file)

for file in pathlib.Path("c").rglob("*.c"):
    clang(file)

for file in pathlib.Path("cxx").rglob("*.cxx"):
    clang(file)

for file in pathlib.Path("rust").rglob("*.rs"):
    proc = subprocess.Popen([
        "rustc",
        "--emit=llvm-ir",
        "-Copt-level=0",
        "-Cpanic=abort",
        "-Csymbol-mangling-version=v0",
        f"{file.parent}/{file.name}",
        "-o",
        f"{file.parent}/{file.stem}.ll",
    ])
    proc.wait();

    proc = subprocess.Popen([
        "opt",
        "-S",
        "--passes=sroa,loop-simplify",
        f"{file.parent}/{file.stem}.ll",
        "-o",
        f"{file.parent}/{file.stem}.ll",
    ])
    proc.wait();

