#include <iostream>
#include <cstddef>

const int MAX_STACK_SIZE = 1000000;

template <typename T>
class Stack {
	ssize_t size, top_ind;
	T* st;
public:
	Stack(ssize_t sz){
		if (sz <= 0)
			std::exception("Size must be greater than zero");
		if (sz > MAX_STACK_SIZE)
			std::exception("Size cannot be greater than MAX_STACK_SIZE");
		size = sz;
		top_ind = -1;
		st = new T[s];
	}
	Stack(const Stack <T>&) {

	}
	Stack(Stack <T>&&);
	~Stack();

};