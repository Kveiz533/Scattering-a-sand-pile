#include "BMPfile.h"

int K_Lenght_Extension_BMP = 6;
int K_Shift_For_Color = 16;

void CreateBMP(uint64_t** &matrix, MatrixCords* matrix_cords, char* output, int &cnt) {
    const int width = matrix_cords->cols;  
    const int height = matrix_cords->rows;
    const size_t row_size = width / 2; 

    BMPHeader bmpHeader;
    BitMapHeader infoHeader;
    Pallete pallete;
    
    bmpHeader.file_size = sizeof(BMPHeader) + sizeof(BitMapHeader) + row_size * height;

    infoHeader.width = width;
    infoHeader.height = height;
    
    int lenght_output = std::strlen(output);
    int len_number = 1;
    int cnt_copy = cnt;
    while (cnt_copy / 10 != 0) {
        ++len_number;
        cnt_copy /= 10;
    }

    int total_len = lenght_output + len_number + K_Lenght_Extension_BMP;
    char* name = new char [total_len];

    CreateName(output, name, cnt, total_len);

    FILE* file = fopen(name, "wb"); 

    fwrite(&bmpHeader,  sizeof(bmpHeader), 1, file); 
    fwrite(&infoHeader,  sizeof(infoHeader), 1, file); 

    for (int i = 0; i < 5; i++) {
        fwrite(&(pallete.colors[i]), sizeof(pallete.colors[i]), 1, file);
    }

    uint64_t color_1 = 0;
    uint64_t color_2 = 0;
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x += 2) {
            color_1 = 0;
            color_2 = 0;
            if (matrix[y][x] < 4) {
                color_1 = matrix[y][x];
            } else {
                color_1 = 4;
            }

            if (matrix[y][x + 1] < 4) {
                color_2 = matrix[y][x + 1];
            } else {
                color_2 = 4;
            }
            uint8_t pixel_value = (color_1 * K_Shift_For_Color) + color_2;
            fwrite(&pixel_value, sizeof(pixel_value), 1, file);
        }
    }
    
    delete []name;
    fclose(file); 
}

void CreateName(char* output, char* name, int &cnt, int total_lenght) {
    for (int i = 0; i < std::strlen(output); i++) {
        name[i] = output[i];
    }
    name[std::strlen(output)] = '\\';
    int cnt_copy = cnt;
    for (int i = total_lenght - K_Lenght_Extension_BMP; i > std::strlen(output); i--) {
        name[i] = ((cnt_copy % 10) + '0');
        cnt_copy /= 10;
    }

    name[total_lenght - 1] = '\0';
    name[total_lenght - 2] = 'p';
    name[total_lenght - 3] = 'm';
    name[total_lenght - 4] = 'b';
    name[total_lenght - 5] = '.';
    
    ++cnt;
}