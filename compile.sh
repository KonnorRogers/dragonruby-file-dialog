# compile_native_dialog_extended () {
#   cd ./nativefiledialog-extended || (echo "Unable to find nativefiledialog-extended submodule" >&2 && exit 1)
#   mkdir -p build
#   cd build
#   cmake -DCMAKE_BUILD_TYPE=Release ..
#   cmake --build .
#   cd ../..
# }
build () {
  compile_native_dialog_extended

  COMPILER_FLAGS="-I./include/mruby \
  -I./include \
  -I./ \
  -I./nativefiledialog-extended/src/include \
  -I/opt/homebrew/include \
  -fPIC"

  ./dragonruby-bind --compiler-flags="$COMPILER_FLAGS" \
    --ffi-module=FileDialog \
    --output=mygame/file_dialog_bindings.c \
    file_dialog.c

  echo "file_dialog_bindings.c created"
  mkdir -p mygame/native/macos

  clang -shared \
    -I./include/mruby \
    -I./include \
    -I./ \
    -I/opt/homebrew/include \
    -fPIC \
    -o mygame/native/macos/file_dialog_bindings.dylib \
    -v \
    mygame/file_dialog_bindings.c
}

build
