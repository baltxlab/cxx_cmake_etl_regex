// by Alexey Pervakov
// baltx@protonmail.com

#pragma once
#include <map>
#include "ListNode.h"

class DblList
{
	ListNode* _head;
	ListNode* _tail;

	unsigned int _nodeCount; // max count is 4,294,967,295

	std::map<int, ListNode*> _lines;
	std::map<int, int> _rands;
public:

	DblList() : _head(nullptr), _tail(nullptr), _nodeCount(0) {};
	~DblList();
	ListNode* push_back(std::string&&, int rnd);
	void update_rnd();

	unsigned int size() const;
	ListNode* first() const;
	ListNode* last() const;
	ListNode* next(ListNode* ln) const;
	int32_t pos(ListNode* ln) const;
};

