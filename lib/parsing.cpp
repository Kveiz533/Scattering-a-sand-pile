#include "parsing.h"

bool Compare(const char* line1, const char* line2) {
    int i = 0;
    while (line1[i] != '\0' && line2[i] != '\0') {
        if (line1[i] != line2[i]) {
            return false;
        }
        ++i;
    }
    if (line1[i] == '\0' && line2[i] == '\0') {
        return true;
    }
    return false;
}

Arguments ParseArguments(int argc, char** argv) {
    Arguments arg;
    for (int i = 1; i < argc; i++) {
        if (Compare(argv[i],"-i") || Compare(argv[i], "--input")) {
            arg.input_file = argv[i + 1];
            i++;
        } else if (Compare(argv[i], "-o") || Compare(argv[i], "-output")) {
            arg.output_file = argv[i + 1];
            i++;
        } else if (Compare(argv[i], "-m") || Compare(argv[i], "--max-iter")) {
            arg.max_iter = atoi(argv[i + 1]);
            i++;
        } else if (Compare(argv[i], "-f") || Compare(argv[i], "--freq")) {
            arg.freq = atoi(argv[i + 1]);
            i++;
        } else {
            std::cerr << "Wrong Argument" << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    return arg;
};

LineArguments ParseLine(char* str) {
    LineArguments line;
    char letter = ' ';
    int i = 0;
    int cnt_tabs = 0;
    bool minus = false;
    while (letter != '\0') {
        letter = str[i];
        if (letter == '\0') {
            break;
        }
        if (letter == '\t') {
            if (minus && cnt_tabs == 0) {
                line.coordinate_x *= -1; //
            } else if (minus && cnt_tabs == 1) {
                line.coordinate_y *= -1; // 
            }
            ++cnt_tabs;
            minus = false;
        } else if (letter == '-') {
            minus = true;
        } else {
            if (cnt_tabs == 0) {
                line.coordinate_x = line.coordinate_x * 10 + (letter - '0');
            } else if (cnt_tabs == 1) {
                line.coordinate_y = line.coordinate_y * 10 + (letter - '0');
            } else {
                line.color = line.color * 10 + (letter - '0');
            }
        }
        ++i;
    }
    return line;
}