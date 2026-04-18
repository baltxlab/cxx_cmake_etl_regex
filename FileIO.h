// by Alexey Pervakov
// baltx@protonmail.com

#pragma once
#include <string>
#include "DblList.h"

void read_data(std::string, DblList&);
void write_data(std::string, DblList&);

void write_binary_data(std::string, DblList&);
void read_binary_data(std::string, DblList&);