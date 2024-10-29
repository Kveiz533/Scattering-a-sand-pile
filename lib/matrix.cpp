#include "matrix.h"
#include "parsing.h"

const size_t K_Buffer_Size = 40; 
const int K_Aloc_Coef = 8;

void AllocMatrix(uint64_t** &matrix, MatrixCords* matrix_cords) {
    int shift_x = 0;
    int shift_y = 0;
    int extra_shift_y = 0;
    int extra_shift_x = 0;

    if (matrix_cords->alloc_left) {
        matrix_cords->cols += K_Aloc_Coef;
        shift_x += K_Aloc_Coef;
        matrix_cords->coeff_x += K_Aloc_Coef;
    } 
    if (matrix_cords->alloc_up) {
        matrix_cords->rows += K_Aloc_Coef;
        shift_y += K_Aloc_Coef;
        matrix_cords->coeff_y += K_Aloc_Coef;
    } 
    if (matrix_cords->alloc_right) {
        matrix_cords->cols += K_Aloc_Coef;
        extra_shift_x += K_Aloc_Coef;
    } 
    if (matrix_cords->alloc_down) {
        matrix_cords->rows += K_Aloc_Coef;
        extra_shift_y += K_Aloc_Coef;
    } 

    uint64_t** new_matrix = new uint64_t*[matrix_cords->rows];
    for (int i = 0; i < matrix_cords->rows; i++) {
        new_matrix[i] = new uint64_t[matrix_cords->cols] {0};
        if (i >= shift_y && i < matrix_cords->rows - extra_shift_y) {
            for (int j = 0; j < matrix_cords->cols - shift_x - extra_shift_x; ++j) {
                new_matrix[i][j + shift_x] = matrix[i - shift_y][j];
            }
        }
    }

    for (int i = 0; i < matrix_cords->rows - shift_y - extra_shift_y; i++) {
        delete [] matrix[i];
    }

    matrix = new_matrix;

    matrix_cords->alloc_down = false;
    matrix_cords->alloc_left = false;
    matrix_cords->alloc_right = false;
    matrix_cords->alloc_up = false;
    matrix_cords->min_y = 0;
    matrix_cords->min_x = 0;
    matrix_cords->max_x = matrix_cords->cols - 1;
    matrix_cords->max_y = matrix_cords->rows - 1;
}

bool DoIteration(uint64_t** &matrix, MatrixCords* matrix_cords, Stack &black_stack) {
    if (black_stack.head == NULL) {
        return true;
    } 

    Stack new_black_stack;;

    while (black_stack.head != NULL) {        
        int16_t x = black_stack.head->coordinate_x + matrix_cords->coeff_x;
        int16_t y = black_stack.head->coordinate_y + matrix_cords->coeff_y;

        if (matrix[y][x] >= 4) {
            matrix[y + 1][x] += 1;
            matrix[y - 1][x] += 1;
            matrix[y][x + 1] += 1;
            matrix[y][x - 1] += 1;
            matrix[y][x] -= 4;
        
            if (y + 1 == matrix_cords->max_y) {
                matrix_cords->alloc_down = true;
            }
            if (y - 1 == matrix_cords->min_y) {
                matrix_cords->alloc_up = true;
            }
            if (x + 1 == matrix_cords->max_x) {
                matrix_cords->alloc_right = true;
            }
            if (x - 1 == matrix_cords->min_x) {
                matrix_cords->alloc_left = true;
            }

            if (matrix[y + 1][x] == 4){
                new_black_stack.push(0, x - matrix_cords->coeff_x, y + 1 - matrix_cords->coeff_y);
            }
            if (matrix[y - 1][x] == 4){
                new_black_stack.push(0, x - matrix_cords->coeff_x, y - 1 - matrix_cords->coeff_y);
            }
            if (matrix[y][x + 1] == 4){
                new_black_stack.push(0, x + 1 - matrix_cords->coeff_x, y - matrix_cords->coeff_y);
            }
            if (matrix[y][x - 1] == 4){
                new_black_stack.push(0, x - 1 - matrix_cords->coeff_x, y - matrix_cords->coeff_y);
            }
            if (matrix[y][x] >= 4){
                new_black_stack.push(0, x - matrix_cords->coeff_x, y - matrix_cords->coeff_y);
            }    

        } 
        black_stack.pop();
    }

    black_stack = new_black_stack;

    if (matrix_cords->alloc_down || matrix_cords->alloc_up || matrix_cords->alloc_right || matrix_cords->alloc_left) {
        AllocMatrix(matrix, matrix_cords);
    }
    
    return false;
}

void FillMatrix(char* file, uint64_t** &matrix, MatrixCords* matrix_cords, Stack* black_stack) {
    char buffer[K_Buffer_Size];
    std::ifstream input_file(file);
    LineArguments current_line; 

    while (input_file) {
        input_file.getline(buffer, K_Buffer_Size);
        if (!input_file) {
            break;
        }
        current_line = ParseLine(buffer);
        matrix[current_line.coordinate_y - matrix_cords->min_y][current_line.coordinate_x - matrix_cords->min_x] = current_line.color;
        if (current_line.color >= 4){
            black_stack->push(current_line.color, current_line.coordinate_x - matrix_cords->min_x, current_line.coordinate_y - matrix_cords->min_y);
            if (current_line.coordinate_x == matrix_cords->min_x) {
                matrix_cords->alloc_left = true;
            } 
            if (current_line.coordinate_x == matrix_cords->max_x) {
                matrix_cords->alloc_right = true;
            } 
            if (current_line.coordinate_y == matrix_cords->min_y) {
                matrix_cords->alloc_up = true;
            } 
            if (current_line.coordinate_y == matrix_cords->max_y) {
                matrix_cords->alloc_down = true;
            }
        }
    }
}

void CreateMatrix(char* file, MatrixCords* matrix_cords) {
    char buffer[K_Buffer_Size];
    std::ifstream input_file(file);
    if (!input_file) { 
        std::cerr << "Error!!! File does not exist!"; 
        std::exit(1); 
    } 

    LineArguments current_line; 

    while (input_file) {
        input_file.getline(buffer, K_Buffer_Size);
        if (!input_file) {
            break;
        }
        current_line = ParseLine(buffer);
        matrix_cords->min_x = std::min(matrix_cords->min_x, current_line.coordinate_x);
        matrix_cords->min_y = std::min(matrix_cords->min_y, current_line.coordinate_y);
        matrix_cords->max_x = std::max(matrix_cords->max_x, current_line.coordinate_x);
        matrix_cords->max_y = std::max(matrix_cords->max_y, current_line.coordinate_y);
    }

    matrix_cords->cols = matrix_cords->max_x - matrix_cords->min_x + 1;
    matrix_cords->rows = matrix_cords->max_y - matrix_cords->min_y + 1;

}

void MakeCorrectSize(uint64_t** &matrix, MatrixCords* matrix_cords) {
    int extra_shift_y = (8 - (matrix_cords->rows % 8)) % 8;
    int extra_shift_x = (8 - (matrix_cords->cols % 8)) % 8;
    matrix_cords->cols += extra_shift_x;
    matrix_cords->rows += extra_shift_y;

    if (extra_shift_x || extra_shift_y) {
        uint64_t** new_matrix = new uint64_t*[matrix_cords->rows];
        for (int i = 0; i < matrix_cords->rows; i++) {
            new_matrix[i] = new uint64_t[matrix_cords->cols] {0};
            if (i < matrix_cords->rows - extra_shift_y) {
                for (int j = 0; j < matrix_cords->cols - extra_shift_x; ++j) {
                    new_matrix[i][j] = matrix[i][j];
                }
            }
        }

        for (int i = 0; i < matrix_cords->rows - extra_shift_y; ++i) {
            delete [] matrix[i];
        }

        matrix = new_matrix;

        matrix_cords->max_x = matrix_cords->cols - 1;
        matrix_cords->max_y = matrix_cords->rows - 1;

    }
}
