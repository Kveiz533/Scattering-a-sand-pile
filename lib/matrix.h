#pragma once
#include <fstream>
#include "structure.h"

void FillMatrix(char* file, uint64_t** &matrix, MatrixCords* matrix_cords, Stack* black_stack);

void AllocMatrix(uint64_t** &matrix, MatrixCords* matrix_cords);

bool DoIteration(uint64_t** &matrix, MatrixCords* matrix_cords, Stack &black_stack);

void CreateMatrix(char* file, MatrixCords* matrix_cords);

void MakeCorrectSize(uint64_t** &matrix, MatrixCords* matrix_cords);
