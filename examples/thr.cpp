#include <thread.hpp>
#include <file.hpp>
#include <pthread.h>

int main() {
	auto fn = [](int a) -> void {
			std::io::stdout().write("Hello world\n");
			std::io::stdout().fwrite("%d\n", 5);
	};
	std::Thread<void(int)> y(fn, 5);
	y.join();
}
