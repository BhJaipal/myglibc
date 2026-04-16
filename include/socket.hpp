#pragma once

#include "file.hpp"

namespace std::net {
	class Socket : public std::io::File {

	public:
		Socket(int fd_): std::io::File(fd_) {}
		Socket(int domain, int type, int protocol);
		Result<int> connect(int port, const char ip[] = "127.0.0.1");
		Result<int> bind(libc::uint16_t port);
		Result<int> listen(libc::size_t backlog);
		Result<Socket> accept();
	};
}
