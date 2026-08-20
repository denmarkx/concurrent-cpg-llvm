FILE="thread"

rustc \
  --emit=llvm-ir \
  $FILE.rs \
  -o $FILE.ll

opt -S \
  --passes="canonicalize-aliases,constmerge,globalopt,mem2reg,early-cse,correlated-propagation,constraint-elimination,sccp,bdce,dce,adce,dse,simplifycfg" \
  $FILE.ll \
  -o $FILE.ll

rustc \
  -Clto=fat \
  -Ccodegen-units=1 \
  -Csave-temps \
  $FILE.rs \
  -o $FILE.temp

rm -r $FILE.temp

find . -type f -name "*after-restriction.bc" \
  -exec llvm-dis {} -o $FILE.lto.ll \;

opt -S \
  --passes="attributor,canonicalize-aliases,constmerge,globalopt,mem2reg,early-cse,correlated-propagation,constraint-elimination,sccp,bdce,dce,adce,dse,simplifycfg" \
  $FILE.lto.ll \
  -o $FILE.lto.ll

find . -name "rmeta*" -exec rm -rf {} +
find . -name "*-cgu*" -exec rm -rf {} +
