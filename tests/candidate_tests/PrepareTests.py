import pathlib, subprocess, shutil, os

ClangPaths = {
    "win32": "*.c",
    "c": "*.c",
    "cxx": "*.cxx"
}

RustCompileOpts = [
    "--emit=llvm-ir",
    "-Copt-level=0",
    "-Cpanic=abort",
    "-Csymbol-mangling-version=v0",
]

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

def rust_single(file):
    cmd = [
        "rustc",
        f"{file.parent}/{file.name}",
        "-o",
        f"{file.parent}/{file.stem}.ll",
    ] + RustCompileOpts

    proc = subprocess.Popen(cmd)
    proc.wait();

def llvm_opt_rust(file):
    proc = subprocess.Popen([
        "opt",
        "-S",
        "--passes=sroa,loop-simplify",
        f"{file.parent}/{file.stem}.ll",
        "-o",
        f"{file.parent}/{file.stem}.ll",
    ])
    proc.wait();

def rust_crate(file):
    crate_path = os.path.join(file.parent, file.stem)
    src_path = os.path.join(crate_path, "src")

    if not os.path.exists(crate_path):
        os.mkdir(crate_path)

    if not os.path.exists(src_path):
        os.mkdir(src_path)
    
    shutil.copy(
        os.path.join(file.parent, "Cargo.toml"),
        os.path.join(crate_path, "Cargo.toml")
    )

    shutil.copy(
        file,
        os.path.join(src_path, "main.rs")
    )

    old_dir = os.getcwd()
    os.chdir(crate_path)

    proc = subprocess.Popen([
        "cargo",
        "rustc",
        "-q",
        "--bin",
        "test",
        "--"
    ] + RustCompileOpts)
    proc.wait();

    output_dir = "target/debug/deps"
    out = None
    for f in pathlib.Path(output_dir).rglob("*.ll"):
        out = f
        break

    if not out:
        return

    shutil.copy(out, f"../{file.stem}.ll")
    os.chdir(old_dir)

    llvm_opt_rust(file)

    shutil.rmtree(crate_path)

for k, v in ClangPaths.items():
    for file in pathlib.Path(k).rglob(v):
        clang(file)


for dir in pathlib.Path("").rglob("rust*"):
    for file in pathlib.Path(dir).glob("*.rs"):
        if (dir == "rust"):
            rust_single(file)
            continue
        rust_crate(file)
