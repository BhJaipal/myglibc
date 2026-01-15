#include <fcntl.h>
#include <fs.hpp>
#include <file.hpp>

int main(int c, char **v) {
	char buf[10];
	int f = open("./data", O_RDWR);
	std::io::File(f).read(buf, 10).unwrap();
	std::io::stdout().write(buf);
	if (c > 1) {
		return !std::fs::does_directory_exist(v[1]);
	} else {
		std::io::stderr().fwrite("Expected dir_name as 2nd argument\n").unwrap();
		return 1;
	}
}
