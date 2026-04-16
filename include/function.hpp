#include "libc.hpp"
#include <string.h>
#include <sys/mman.h>
#ifndef NULL
#define NULL (void*)0
#endif

namespace std {
template <class T> class function;

template <class Ret, class ...Args>
class function<Ret(Args...)> {
	using Fn = Ret(*)(Args...);
	Ret (*fn_ptr)(Args...);
	bool is_not_lambda;
	libc::size_t alloc_size;

public:
	function(Ret(*fn)(Args...)) {
		fn_ptr = fn;
		is_not_lambda = true;
	}
	function() {
		is_not_lambda = true;
	}
	template<class T>
	function(T *fn) {
		fn(8);
	}
	Ret operator()(Args... args) {
		return fn_ptr(args...);
	}

	void operator=(int* fn) {
		((void(*)(int))fn)(7);
	}
	operator Fn() {
		return fn_ptr;
	}
};
}
