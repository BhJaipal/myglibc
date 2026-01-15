#include <stdio.h>
#include <test.hpp>

test();

int main(int argc, char *argv[]) {
	TestResult res = enable();

	// enable();
	if (res == TestResult::PASS) {
		printf("\e[92mTest passed\n\e[0m");
		return 0;
	} else {
		printf("\e[91mTest failed\n\e[0m");
	}
	return 1;
}
