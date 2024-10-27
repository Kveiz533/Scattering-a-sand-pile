#pragma once
#include <cinttypes>
#include <iostream>

struct Arguments {
    char* input_file;
    char* output_file;
    int max_iter = 0;
    int freq = 0;
};

struct MatrixCords{
    int16_t min_x = SHRT_MAX;
    int16_t min_y = SHRT_MAX;
    int16_t max_x = SHRT_MIN;
    int16_t max_y = SHRT_MIN;

    int16_t coeff_x = 0;
    int16_t coeff_y = 0;

    int16_t cols = 0;
    int16_t rows = 0;

    bool alloc_left = false;
    bool alloc_right = false;
    bool alloc_up = false;
    bool alloc_down = false;
};

struct LineArguments {
    uint64_t color = 0;
    int16_t coordinate_x = 0;
    int16_t coordinate_y = 0;

};

struct Node {
    uint64_t color = 0;
    int16_t coordinate_x = 0;
    int16_t coordinate_y = 0;
    Node* next = NULL;
};

struct Stack {
    Node* head = NULL;
    void push(uint64_t color, int16_t coordinate_x, int16_t coordinate_y);
    void pop();
    void del();
};
