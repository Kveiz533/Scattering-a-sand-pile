#include "BMPfile.h"

int K_lenght_extension_bmp = 6;

void CreateBMP(uint64_t** &matrix, MatrixCords* matrix_cords, char* output, int &cnt) {
    const int width = matrix_cords->cols;  
    const int height = matrix_cords->rows;
    const size_t row_size = width / 2; 
        
    BMPHeader bmpHeader;
    BMPInfoHeader infoHeader;
    
    bmpHeader.file_size = sizeof(BMPHeader) + sizeof(BMPInfoHeader) + row_size * height;

    infoHeader.width = width;
    infoHeader.height = height;

    uint8_t palette[5][4] = {
        {255, 255, 255, 0}, 
        {0, 255, 0, 0},     
        {128, 0, 128, 0},   
        {0, 255, 255, 0},   
        {0, 0, 0, 0}
    };

    int lenght = std::strlen(output);
    int len_number = 1;
    int cnt_copy = cnt;
    while (cnt_copy / 10 != 0) {
        ++len_number;
        cnt_copy /= 10;
    }

    int total_len = lenght + len_number + K_lenght_extension_bmp;
    char* name = new char [total_len];

    CreateName(output, name, cnt, total_len);

    FILE* file = fopen(name, "w+"); 

    fwrite(&bmpHeader,  sizeof(bmpHeader), 1, file); 
    fwrite(&infoHeader,  sizeof(infoHeader), 1, file); 

    for (int i = 0; i < 5; i++) {
        fwrite(&palette[i], sizeof(palette[i]), 1, file);
    }

    uint64_t color1 = 0;
    uint64_t color2 = 0;
    for (int y = height - 1; y >= 0; y--) {
        for (int x = 0; x < width; x += 2) {
            if (matrix[y][x] <= 4) {
                color1 = matrix[y][x];
            } else {
                color1 = 4;
            }

            if (matrix[y][x + 1] <= 4) {
                color2 = matrix[y][x + 1];
            } else {
                color2 = 4;
            }

            uint8_t pixel_value = (color1 * 16) + color2;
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
    for (int i = total_lenght - K_lenght_extension_bmp; i > std::strlen(output); i--) {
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