#include <thread.hpp>
#include <file.hpp>
#include <pthread.h>

int main() {
	auto fn = []() {
			std::io::stdout().write("Hello world\n");
	};
	pthread_t thr;
	pthread_create(&thr, NULL, (void*(*)(void*))((void(*)())fn), NULL);
	pthread_join(thr, NULL);
	std::Thread<void()> y(fn);
	y.join();
}
