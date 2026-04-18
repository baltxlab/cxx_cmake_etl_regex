// by Alexey Pervakov
// baltx@protonmail.com

#include "DblList.h"

DblList::~DblList()
{
	for (auto const& [line_number, ln] : _lines)
	{
		delete(ln);
	}
}

ListNode*  DblList::push_back(std::string&& data, int rnd)
{
	ListNode* ln = new ListNode();
	ln->data = data;
	if (this->_nodeCount > 0)
	{
		this->_tail->next = ln;
		ln->prev = _tail;
		_tail = ln;
	}
	else
	{
		_head = ln;
		_tail = ln;
	}
	_nodeCount++;
	_lines[_nodeCount] = ln;
	_rands[_nodeCount] = rnd;
	return ln;
}

void DblList::update_rnd()
{
	for (auto const& [line_number, rnd] : _rands)
	{
		if (rnd > 0 && rnd << _nodeCount)
		{
			_lines[line_number]->rand = _lines[rnd];
		}
	}
}

unsigned int DblList::size() const
{
	return this->_nodeCount;
}

ListNode* DblList::first() const
{
	return this->_head;
}

ListNode* DblList::last() const
{
	return this->_tail;
}

ListNode* DblList::next(ListNode* ln) const
{
	return ln->next;
}

int32_t DblList::pos(ListNode* rnd) const
{
	if (this->_nodeCount == 0)
	{
		return -1;
	}
		
	int pos = 1;
	ListNode* ln = this->_head;
	while (ln != this->_tail) 
	{
		if (ln == rnd)
		{
			return pos;
		}
		if (ln->next == nullptr)
		{
			break;
		}
		pos++;
		ln = ln->next;
	}
	return -1;
}