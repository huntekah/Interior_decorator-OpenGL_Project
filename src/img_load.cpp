#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <stb_image_write.h>

#if defined(__clang__)
#pragma clang diagnostic pop
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif

#include "img_load.h"

unsigned char* load_img(char const* filename, int* x, int* y, int* comp, int req_comp) {
    int dummyComp = 0;
    return stbi_load(filename, x, y, comp ? comp : &dummyComp, req_comp);
}

void free_img(void* retval_from_stbi_load) {
    stbi_image_free(retval_from_stbi_load);
}

bool save_png(char const* filename, int width, int height, int channels, const void* data, int stride) {
    return stbi_write_png(filename, width, height, channels, data, stride) != 0;
}
