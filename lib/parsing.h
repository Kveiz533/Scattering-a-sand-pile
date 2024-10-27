#pragma once
#include <fstream>
#include "structure.h"

Arguments ParseArguments(int argc, char** argv);

LineArguments ParseLine(char* str);

bool Compare(const char* line1, const char* line2);