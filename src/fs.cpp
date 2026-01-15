#include <fs.hpp>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

namespace std::fs {
	char *getcwd() {
		return getenv("PWD");
	}
	bool does_file_exist(char *file) {
		int fd = open64(file, O_RDONLY);
		if (fd == -1) {
			return false;
		}
		close(fd);
		return true;
	}
	bool does_directory_exist(char *file) {
		int fd = open64(file, O_RDONLY | O_DIRECTORY);
		if (fd == -1) {
			return false;
		}
		close(fd);
		return true;
	}
	void tmp_name(const char *prefix, char *out, int max_len) {
		unsigned int seed = time(NULL);
		char min = '0';
		char max = 'z';
		int min_len = 5;
		int len = rand_r(&seed)  % (max_len - min_len + 1) + min_len;

		int start_pos = 0;
		if (strcmp(prefix, "")) {
			strcpy(out, prefix);
			start_pos = strlen(prefix) + 1;
			out[start_pos - 1] = '-';
		}
		memset(out + start_pos, 0, len);
		seed = time(NULL);
		for (int i= 0; i < len; i++) {
			char chr = rand_r(&seed) % (max - min + 1) + min;
			chr %= (max + 1);
			out[start_pos + i] = chr;
		}
	}
}
