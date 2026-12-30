#pragma once

unsigned char* load_img(char const* filename, int* x, int* y, int* comp = nullptr, int req_comp = 3);
void free_img(void* retval_from_stbi_load);
bool save_png(char const* filename, int width, int height, int channels, const void* data, int stride);
