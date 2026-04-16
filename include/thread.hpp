extern "C" {
#include <pthread.h>
}
#include <initializer_list.hpp>

namespace std {
template<class T>
class Thread;

template<class Ret, class ...Args>
class Thread<Ret(Args...)> {
	pthread_t thr;
	void* (*fn_)(void*);
	void *args_;
public:
	Thread(Ret (*fn)(Args...), Args... args) {
		initializer_list<Args...> args__ = {args...};
		args_ = args__.mut_begin();
		fn_ = (void*(*)(void*))fn;
		pthread_create(&thr, NULL, fn_, args_);
	}

	void join() {
		pthread_join(thr, NULL);
	}
};
}
