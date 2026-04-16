#include "socket.hpp"
#include <stdio.h>
#include <sys/socket.h>

int main() {
	std::net::Socket client(AF_INET, SOCK_STREAM, 0);
	client.connect(5173);
	client.write("GET / HTTP/1.1\r\nHost: http://localhost:5173\r\n\r\nNig...").unwrap();
	char buf[200] = "";
	client.read(buf, 200).unwrap();
	client.close();
	printf("res: %s\n", buf);
}
