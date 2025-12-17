#include <dragonruby.h>
#include <mruby/array.h>
#include <nfd.h>

static drb_api_t *drb_api;

// static double add_all_rec(mrb_state *mrb, double acc, mrb_int argc, mrb_value *args) {
//   double sum = acc;
//   for (int i = 0; i < argc; i++) {
//     mrb_value value = args[i];
//     enum mrb_vtype type = mrb_type(value);
//     if (type == MRB_TT_FLOAT) {
//       sum += mrb_float(value);
//     } else if (type == MRB_TT_FIXNUM) {
//       sum += mrb_fixnum(value);
//     } else if (type == MRB_TT_ARRAY) {
//       sum = add_all_rec(mrb, sum, RARRAY_LEN(value), RARRAY_PTR(value));
//     } else {
//       drb_api->mrb_raise(mrb, drb_api->drb_getruntime_error(mrb), "Unsupported type");
//     }
//   }
//   return sum;
// }

// static mrb_value add_all(mrb_state *mrb, mrb_value self) {
//   mrb_value *args = 0;
//   mrb_int argc = 0;
//   drb_api->mrb_get_args(mrb, "*", &args, &argc);
//   return drb_api->drb_float_value(mrb, add_all_rec(mrb, 0, argc, args));
// }

// DRB_FFI_EXPORT
// void drb_register_c_extensions_with_api(mrb_state *state, struct drb_api_t *api) {
//   drb_api = api;
//   struct RClass *FFI = drb_api->mrb_module_get(state, "FFI");
//   struct RClass *module = drb_api->mrb_define_module_under(state, FFI, "CExt");
//   struct RClass *base = state->object_class;
//   struct RClass *Adder = drb_api->mrb_define_class_under(state, module, "Adder", base);
//   drb_api->mrb_define_method(state, Adder, "add_all", add_all, MRB_ARGS_REQ(1));
// }

// Initialize NFD (call once at startup)
// DRB_FFI
// int nfd_initialize() {
//     return NFD_Init() == NFD_OKAY ? 1 : 0;
// }

// Quit NFD (call once at shutdown)
// DRB_FFI
// void nfd_quit() {
//     NFD_Quit();
// }


// DRB_FFI
// nfdresult_t nfd_get_file (const char* filter_name, const char* filter_spec) {
//     NFD_Init();

//     nfdchar_t *outPath;
//     nfdfilteritem_t filters[2] = {{"Source code", "c,cpp,cc"}, {"Headers", "h,hpp"}};

//     nfdresult_t result = NFD_OpenDialog(&outPath, filters, 2, NULL);

//     if (result == NFD_OKAY) {
//         printf("Selected file: %s\n", outPath);
//         NFD_FreePath(outPath);
//     } else if (result == NFD_CANCEL) {
//         printf("User cancelled.\n");
//     } else {
//         printf("Error: %s\n", NFD_GetError());
//     }

//     NFD_Quit();
//     return result;
// }

// static char file_content_buffer[1024 * 1024]; // 1MB buffer

// DRB_FFI
// const char* nfd_read_file(const char* filepath) {
//     if (!filepath) {
//         printf("Error: NULL filepath\n");
//         return NULL;
//     }

//     FILE *file = fopen(filepath, "rb");
//     if (!file) {
//         printf("Error: Could not open file: %s\n", filepath);
//         return NULL;
//     }

//     // Get file size
//     fseek(file, 0, SEEK_END);
//     long file_size = ftell(file);
//     fseek(file, 0, SEEK_SET);

//     // Check if file fits in buffer
//     if (file_size >= sizeof(file_content_buffer)) {
//         printf("Error: File too large (%ld bytes, max %zu)\n",
//                file_size, sizeof(file_content_buffer) - 1);
//         fclose(file);
//         return NULL;
//     }

//     // Read file
//     size_t bytes_read = fread(file_content_buffer, 1, file_size, file);
//     file_content_buffer[bytes_read] = '\0';

//     fclose(file);
//     return file_content_buffer;
// }

    // // Example 2: Open multiple files
    // const nfdpathset_t *pathSet;
    // result = NFD_OpenDialogMultiple(&pathSet, filters, 2, NULL);

    // if (result == NFD_OKAY) {
    //     nfdpathsetsize_t numPaths;
    //     NFD_PathSet_GetCount(pathSet, &numPaths);

    //     for (nfdpathsetsize_t i = 0; i < numPaths; i++) {
    //         nfdchar_t *path;
    //         NFD_PathSet_GetPath(pathSet, i, &path);
    //         printf("Path %lu: %s\n", (unsigned long)i, path);
    //         NFD_PathSet_FreePath(path);
    //     }
    //     NFD_PathSet_Free(pathSet);
    // }

    // // Example 3: Save file dialog
    // result = NFD_SaveDialog(&outPath, filters, 2, NULL, "output.txt");

    // if (result == NFD_OKAY) {
    //     printf("Save to: %s\n", outPath);
    //     NFD_FreePath(outPath);
    // }

    // // Example 4: Pick folder
    // result = NFD_PickFolder(&outPath, NULL);

    // if (result == NFD_OKAY) {
    //     printf("Selected folder: %s\n", outPath);
    //     NFD_FreePath(outPath);
    // }

    // NFD_Quit();
    // return 0;


// DRB_FFI
// nfdresult_t get_file () {
//     NFD_Init();

//     nfdchar_t *outPath;
//     nfdfilteritem_t filters[2] = {{"Source code", "c,cpp,cc"}, {"Headers", "h,hpp"}};

//     nfdresult_t result = NFD_OpenDialog(&outPath, filters, 2, NULL);

//     if (result == NFD_OKAY) {
//         printf("Selected file: %s\n", outPath);
//         NFD_FreePath(outPath);
//     } else if (result == NFD_CANCEL) {
//         printf("User cancelled.\n");
//     } else {
//         printf("Error: %s\n", NFD_GetError());
//     }

//     NFD_Quit();
//     return result;
// }
