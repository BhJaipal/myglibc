#include <file.hpp>
using namespace libc;

extern "C" {
#include <unistd.h>
#include <stdio.h>
#include <string.h>
}

namespace std::io {
	Result<int> File::write(const char *msg, libc::size_t n) {
		int x;
		if (n == INT64_MAX) {
			x = ::write(fd, msg, ::strlen(msg));
		} else x = ::write(fd, msg, n);
		return Result<int>(x, x == -1);
	}
	Result<int> File::read(char *msg, libc::size_t n) {
		int x = ::read(fd, msg, n);
		return Result<int>(x, x == -1);
	}

	Result<int> File::fwrite(const char *fmt, ...) {
		libc::va_list args;
		va_start(args, fmt);
		char out[100] = "";
		::vsprintf(out, fmt, args);
		va_end(args);
		return write(out);
	}

	Result<int> File::close() {
		int out = ::close(fd);
		return Result<int>(out, out == -1);
	}
}
