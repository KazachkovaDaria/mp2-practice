#ifndef Stack_H
#define Stack_H


#include <iostream>
#include <cstddef>
using ssize_t = std::ptrdiff_t;

const int MAX_STACK_SIZE = 1000000;

template <typename T>
class Stack {
	ssize_t size, top_ind;
	T* st;
public:
	Stack(ssize_t sz){
		if (sz <= 0)
			throw std::exception("Size must be greater than zero");
		if (sz > MAX_STACK_SIZE)
			throw std::exception("Size cannot be greater than MAX_STACK_SIZE");
		size = sz;
		top_ind = -1;
		st = new T[sz];
	}

	Stack(const Stack <T>&_st):size(_st.size), top_ind(_st.top_ind){
		st = new T[size];
		for (ssize_t i = 0; i < size; i++)
			st[i] = _st.st[i];
	}

	Stack(Stack <T>&&) : size(_st.size), top_ind(_std.yop_ind) {
		st = _st.st;
		_st.st = nullptr;
		_st.size = 0;
		_st.top_index = -1;
	}

	~Stack() {
		delete[] st;
	}

	void push(const T& x)
	{
		if (Is_Full())
			throw std::exception("Stack overflow");
		st[++top_ind] = x;
	}

	void pop()
	{
		if (Is_Empty())
			throw std::exception("Stack is empty");
		top_ind--;
	}

	T top() const {
		if (Is_Empty())
			throw std::exception("Stack is empty");
		return st[top_ind];
	}

	const Stack<T>& operator = (const Stack<T>& s)
	{
		if (this == &s)
			return *this;
		if (size != s.size)
		{
			T* temp = new T[s.size];
			delete[] st;
			st = temp;
			size = s.size;
		}
		top_ind = s.top_ind;
		for (ssize_t i = 0; i <= top_ind; i++)
		{
			st[i] = s.st[i];
		}
		return *this;
	}
	Stack <T>& operator = (Stack <T>&& s) {
		delete[] st;
		st = s.st;
		s.st = nullptr;
		size = s.size;
		s.size = 0;
		top_ind = s.top_ind;
		s.top_ind = 1;
		return *this;
	}

	bool Is_Full() const {
		return top_ind == size - 1;
	}

	bool Is_Empty() const {
		return top_ind == -1;
	}

	bool operator == (const Stack <T> s) const {
		if (this == &s)
			return true;
		if (top_ind != s.top_ind)
			return false;
		for (ssize_t i = 0; i < top_ind; i++)
			if (st[i] != s.st[i])
				return false;
		return true;
	}

	bool operator != (const Stack<T> s)const {
		return !(*this == s);
	}
};
#endif