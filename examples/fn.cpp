#include <function.hpp>
#include <file.hpp>

int main (int argc, char *argv[]) {
	int k = 9;
	std::function<void(int)> a;
	auto x = [k](int x) {
		std::io::stdout().fwrite("A: %d %d\n", x, k).unwrap();
	};
	x(7);
	a = (int*)&x;
	a(7);
	return 0;
}
