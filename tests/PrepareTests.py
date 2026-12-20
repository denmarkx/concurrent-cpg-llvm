import pathlib, subprocess

for file in pathlib.Path("c").rglob("*.c"):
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
