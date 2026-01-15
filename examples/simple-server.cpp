#include <file.hpp>
#include <socket.hpp>
#include <sys/socket.h>


int main (int argc, char *argv[], char *envp[]) {
	std::net::Socket server(PF_INET, SOCK_STREAM, PF_UNSPEC);
	if (server.bind(5173).unwrap() < 0) {
		std::io::stdout().write("Failed to bind port to socket\n").unwrap();
		return 1;
	}
	if (server.listen(5).unwrap() < 0) {
		std::io::stdout().write("Failed to listen to server\n").unwrap();
		return 1;
	}
	std::io::stdout().write("Server started at http://localhost:5173/\n").unwrap();
	while (true) {
		std::net::Socket client = server.accept().unwrap();
		char msg[50];
		int n = 0;
		std::io::stdout().write("Client Request: \n").unwrap();
		do {
			Result<int> res = client.read(msg, 50);
			n = res.unwrap();
			std::io::stdout().write(msg, n).unwrap();
			std::io::stdout().fwrite("Read: %d\n", n).unwrap();
        } while (n == 50);

		char res[] = "HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\n\r\nHello world\n";
		client.write(res).unwrap();
		client.close();
	}
	return 0;
}
