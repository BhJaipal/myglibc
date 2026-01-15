#include <asm-generic/errno.h>
#include <errno.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

template<class T>
class Result {
	int err_;
	T result;
public:
	int is_err;
	Result(T value, int e): result(value) {
		is_err = e;
		if (e) {
			err_ = errno;
		}
	}

	T unwrap() {
		if (is_err) {
			perror(strerror(err_));
			exit(1);
		}
		return result;
	}
	bool is_some() {
		return !is_err;
	}
	int err() {
		if (!is_err) {
			printf("\x1b[31mUnexpected Situation: \x1b[0mNo error occured\n");
			exit(1);
		}
		return err_;
	}
};
