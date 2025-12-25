#include <dragonruby.h>
#include <nfd.h>
#include <mruby.h>
#include <mruby/array.h>
#include <stdio.h>
#include <stdlib.h>
#include <nfd_sdl2.h>

static drb_api_t *drb_api;
mrb_state *global_state;  // Make it global so signal handler can access it

/* Exit handler function */

static mrb_value file_dialog_cleanup(mrb_state *mrb, mrb_value self) {
    NFD_Quit();
    return mrb_nil_value();
}

static mrb_value file_dialog_open(mrb_state *mrb, mrb_value self) {
  nfdu8char_t *outPath;
  nfdu8filteritem_t filters[2] = { { "Source code", "c,cpp,cc" }, { "Headers", "h,hpp" } };
  nfdopendialogu8args_t args = {0};
  args.filterList = filters;
  args.filterCount = 2;
  nfdresult_t result = NFD_OpenDialogU8_With(&outPath, &args);
    // drb_api->SDL_WaitThread(drb_api->SDL_ThreadID(), )
    // NFD_GetNativeWindowFromSDLWindow(sdlWindow /* SDL_Window* */, &args.parentWindow);
  if (result == NFD_OKAY)
  {
      puts("Success!");
      puts(outPath);
      NFD_FreePathU8(outPath);
  }
  else if (result == NFD_CANCEL)
  {
      puts("User pressed cancel.");
  }
  else
  {
      printf("Error: %s\n", NFD_GetError());
  }
  return mrb_nil_value();
}

static void file_dialog_mrb_at_exit(mrb_state *state) {
  NFD_Quit();
  return;
}

static void file_dialog_at_exit() {
  NFD_Quit();
  return;
}

DRB_FFI_EXPORT
void drb_register_c_extensions_with_api(mrb_state *state, struct drb_api_t *api) {
    NFD_Init();
    drb_api = api;
    struct RClass *FileDialog = drb_api->mrb_define_module(state, "FileDialog");
    drb_api->mrb_define_module_function(state, FileDialog, "open", file_dialog_open, MRB_ARGS_NONE());
    drb_api->mrb_define_module_function(state, FileDialog, "cleanup", file_dialog_cleanup, MRB_ARGS_NONE());
    drb_api->mrb_state_atexit(state, file_dialog_mrb_at_exit);
    atexit(file_dialog_at_exit);
    printf("* INFO: C extension 'FileDialog' registration completed.\n");
}
