#include "file.hpp"
#include <libc.hpp>
#include <socket.hpp>

extern "C" {
	namespace libc {
		namespace net {
#include <netinet/in.h>
#include <arpa/inet.h>
		}
#include <unistd.h>
	}
#include <sys/syscall.h>
}
#include <limits.h>

using libc::net::in_addr_t;

namespace std::net {
	Socket::Socket(int domain, int type, int protocol) : std::io::File(-1) {
		fd = libc::syscall(SYS_socket, domain, type, protocol);
		if (fd == ULONG_MAX) {
			io::stdout().write("Failed to connect socket\n").unwrap();
			perror(strerror(errno));
			libc::syscall(SYS_exit, 1);
		}
	}
	Result<int> Socket::connect(int port, const char ip[]) {
		libc::net::sockaddr_in addr;
		addr.sin_family = AF_INET;
		addr.sin_port = libc::net::htons(port);
		addr.sin_addr.s_addr = libc::net::inet_addr(ip);
		int bound = libc::syscall(SYS_connect, fd, (libc::size_t)&addr, sizeof(addr));
		return Result<int>(bound, bound == -1);
	}
	Result<int> Socket::bind(libc::uint16_t port) {
		libc::net::sockaddr_in addr;
		addr.sin_family = AF_INET;
		addr.sin_port = libc::net::htons(port);
		addr.sin_addr.s_addr = libc::net::htonl(INADDR_ANY);
		int bound = libc::syscall(SYS_bind, fd, (libc::size_t)&addr, sizeof(addr));
		return Result<int>(bound, bound == -1);
	}

	Result<int> Socket::listen(libc::size_t backlog) {
		int x = libc::syscall(SYS_listen, fd, backlog);
		return Result<int>(x, x == -1);
	}
	Result<Socket> Socket::accept() {
		libc::net::sockaddr_in client_Addr;
		libc::net::socklen_t client_len = sizeof(client_Addr);
		int client = libc::syscall(SYS_accept, fd, (libc::size_t)&client_Addr, (libc::size_t)&client_len);
		return Result<Socket>(Socket(client), client == -1);
	}
}
