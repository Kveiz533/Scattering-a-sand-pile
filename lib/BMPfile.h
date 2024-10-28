#pragma once
#include <cinttypes>
#include "structure.h"

#pragma pack(push, 1)

const int K_Size_Of_BMPHeader = 14;
const int K_Size_Of_BMPInfoHeader = 40;
const int K_Bit_Per_Pixel = 4;
const int K_Colores_In_Color_Table = 5;
const int K_Number_Of_Color_Planes = 1;
const int K_BMP_Signature= 0x4D42;

struct Pallete {
    uint8_t colors[5][4] = {
        {255, 255, 255, 0}, 
        {0, 255, 0, 0},     
        {128, 0, 128, 0},   
        {0, 255, 255, 0},   
        {0, 0, 0, 0}
    };
};

struct BMPHeader {
    uint16_t signature = K_BMP_Signature;
    uint32_t file_size  = 0;
    uint16_t reserved_1 = 0;
    uint16_t reserved_2 = 0;
    uint32_t offset = K_Size_Of_BMPHeader + K_Size_Of_BMPInfoHeader + K_Colores_In_Color_Table * K_Bit_Per_Pixel;
};

struct BitMapHeader {
    uint32_t header_size = sizeof(BitMapHeader);
    int32_t width;
    int32_t height;
    uint16_t planes = K_Number_Of_Color_Planes;
    uint16_t bit_per_pixel = K_Bit_Per_Pixel;
    uint32_t compression = 0;
    uint32_t image_size = 0;
    int32_t x_pixels_per_meter = 0;
    int32_t y_pixels_per_meter = 0;
    uint32_t colores_in_color_table = K_Colores_In_Color_Table;
    uint32_t important_color_count = 0;
};

#pragma pack(pop)

void CreateBMP(uint64_t** &matrix, MatrixCords* matrix_cords, char* output, int &cnt);

void CreateName(char* output, char* name, int &cnt, int total_lenght);
