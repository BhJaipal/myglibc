#include <fs.hpp>
#include <file.hpp>

int main (int argc, char *argv[]) {
	char out[20] = "";
	std::fs::tmp_name("", out);
	std::io::stdout().fwrite("Name: %s\n", out);
	return 0;
}
