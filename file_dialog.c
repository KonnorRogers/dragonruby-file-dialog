#include <dragonruby.h>
#include <nfd.h>

// Initialize NFD (call once at startup)
DRB_FFI
int nfd_initialize() {
    return NFD_Init() == NFD_OKAY ? 1 : 0;
}

// Quit NFD (call once at shutdown)
DRB_FFI
void nfd_quit() {
    NFD_Quit();
}


DRB_FFI
nfdresult_t nfd_get_file (const char* filter_name, const char* filter_spec) {
    NFD_Init();

    nfdchar_t *outPath;
    nfdfilteritem_t filters[2] = {{"Source code", "c,cpp,cc"}, {"Headers", "h,hpp"}};

    nfdresult_t result = NFD_OpenDialog(&outPath, filters, 2, NULL);

    if (result == NFD_OKAY) {
        printf("Selected file: %s\n", outPath);
        NFD_FreePath(outPath);
    } else if (result == NFD_CANCEL) {
        printf("User cancelled.\n");
    } else {
        printf("Error: %s\n", NFD_GetError());
    }

    NFD_Quit();
    return result;
}

static char file_content_buffer[1024 * 1024]; // 1MB buffer

DRB_FFI
const char* nfd_read_file(const char* filepath) {
    if (!filepath) {
        printf("Error: NULL filepath\n");
        return NULL;
    }

    FILE *file = fopen(filepath, "rb");
    if (!file) {
        printf("Error: Could not open file: %s\n", filepath);
        return NULL;
    }

    // Get file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Check if file fits in buffer
    if (file_size >= sizeof(file_content_buffer)) {
        printf("Error: File too large (%ld bytes, max %zu)\n",
               file_size, sizeof(file_content_buffer) - 1);
        fclose(file);
        return NULL;
    }

    // Read file
    size_t bytes_read = fread(file_content_buffer, 1, file_size, file);
    file_content_buffer[bytes_read] = '\0';

    fclose(file);
    return file_content_buffer;
}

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

