#pragma once

namespace std::fs {
	/** Gives current working dir by ENV[["PWD"]] */
	char *getcwd();
	bool does_file_exist(char *file);
	bool does_directory_exist(char *file);

	/**
	 * @prefix: Select prefix without -
	 * @max_len: does not include prefix length
	 */
	void tmp_name(const char *prefix, char *out, int max_len = 10);
}
