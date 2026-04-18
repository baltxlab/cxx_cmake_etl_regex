// by Alexey Pervakov
// baltx@protonmail.com

#include <iostream>
#include <fstream>
#include <regex>
#include "FileIO.h"


void read_data(std::string fileName, DblList& lines)
{
	std::ifstream file(fileName);
	if (!file.is_open())
	{
		std::cerr << "Unable to open \"" << fileName << "\" file." << std::endl;
		return;
	}

	
	std::match_results<std::string::const_iterator> mr;
	std::regex rx(R"(;\s*[-+]?\s*\d+\s*$)");
	std::regex_constants::match_flag_type fl =
		std::regex_constants::match_default;

	std::string line;
	while (std::getline(file, line))
	{
		
		if (std::regex_search(line, mr, rx, fl))
		{
			int val = std::stoi(mr.str().substr(1));
			lines.push_back(line.substr(0, mr.position()), val);
		}
	}

	file.close();
}

void write_data(std::string fileName, DblList& lines)
{
	std::ofstream file(fileName);
	if (!file.is_open())
	{
		std::cerr << "Unable to open \"" << fileName  << "\" file." << std::endl;
		return;
	}

	ListNode* ln = lines.first();
	while(true)
	{
		file << lines.pos(ln->rand) << ";" << ln->data << std::endl;
		if (ln->next == nullptr)
		{
			break;
		}
		ln = ln->next;
	}

	file.close();
}

void write_binary_data(std::string fileName, DblList& lines)
{
	if (lines.size() == 0)
	{
		std::cerr << "Empty data set. Nothing to write." << std::endl;
	}

	std::fstream file(fileName, std::ios::out | std::ios::binary | std::ios::trunc);
	if (!file.is_open())
	{
		std::cerr << "Unable to open \"" << fileName << "\" file." << std::endl;
		return;
	}

	uint32_t item_size;
	int32_t rnd;
	ListNode* ln = lines.first();
	while (true)
	{
		item_size = ln->data.size();

		rnd = lines.pos(ln->rand);
		file.write(reinterpret_cast<const char*>(&item_size), sizeof(item_size));
		file.write(reinterpret_cast<const char*>(&rnd), sizeof(rnd));

		file << ln->data;

		if (ln->next == nullptr)
		{
			break;
		}
		ln = ln->next;
	}

	file.close();
}


void read_binary_data(std::string fileName, DblList& lines)
{

	std::fstream file(fileName, std::ios::in | std::ios::binary);
	if (!file.is_open())
	{
		std::cerr << "Unable to open \"" << fileName << "\" file." << std::endl;
		return;
	}

	uint32_t item_size;
	int32_t rnd;


	file.seekg(0, std::ios::beg);
	while (true)
	{
		if (file.read((char*)&item_size, sizeof(item_size)))
		{
			file.read((char*)&rnd, sizeof(rnd));

			if (item_size > 0)
			{
				std::string data;
				data.resize(item_size);
				file.read(&data[0], item_size);
				lines.push_back(std::move(data), rnd);
			}
		}
		else
		{
			break;
		}
	}

	file.close();
}