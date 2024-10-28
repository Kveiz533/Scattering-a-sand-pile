#include <lib/matrix.h>
#include <lib/parsing.h>
#include <lib/BMPfile.h>

int main(int argc, char** argv) {
    Arguments arg;
    Stack black_stack;
    MatrixCords matrix_cords;
    arg = ParseArguments(argc, argv);
    CreateMatrix(arg.input_file, &matrix_cords);

    uint64_t** matrix = new uint64_t*[matrix_cords.rows];
    for (int i = 0; i < matrix_cords.rows; i++) {
        matrix[i] = new uint64_t[matrix_cords.cols] {0};
    }

    FillMatrix(arg.input_file, matrix, &matrix_cords, &black_stack);
    AllocMatrix(matrix, &matrix_cords);
    MakeCorrectSize(matrix, &matrix_cords);

    bool finished = false;
    bool iter_done = false;
    int cnt = 1;
    
    for (int iter = 1; iter <= arg.max_iter; iter++) {
        finished = DoIteration(matrix, &matrix_cords, &black_stack, iter_done);

        if (arg.freq != 0 && iter % arg.freq == 0 && iter_done) {
            CreateBMP(matrix, &matrix_cords, arg.output_file, cnt);
        }

        if (!iter_done) {
            --iter;
        }

        if (finished) {
            break;
        }

    }

    black_stack.del();

    if (arg.freq == 0) {
        CreateBMP(matrix, &matrix_cords, arg.output_file, cnt);
    }

    for (int i = 0; i < matrix_cords.rows; i++) {
        delete [] matrix[i];
    }
    delete []matrix;

    return 0;
}
