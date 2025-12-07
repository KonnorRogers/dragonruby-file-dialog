GTK.ffi_misc.gtk_dlopen("file_dialog_bindings")

module FileDialog
  extend FFI::FileDialog
end

def tick(args)
  # puts FileDialog.square(42.0)
  puts File.read("../../../x.js")
end
