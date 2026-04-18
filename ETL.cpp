// by Alexey Pervakov
// baltx@protonmail.com

#include <iostream>

#include "DblList.h"
#include "FileIO.h"

int main()
{
	std::cout << "Regex data processing." << std::endl;

	DblList list;
	read_data("C:\\tmp\\data.txt", list);
	list.update_rnd();
	write_binary_data("C:\\tmp\\binary.dat", list);

	DblList list1;
	read_binary_data("C:\\tmp\\binary.dat", list1);
	list1.update_rnd();
	write_data("C:\\tmp\\data_copy.txt", list1);

	return 0;
}
