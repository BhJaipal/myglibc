#pragma once

#include "libc.hpp"
#include "memory-arena.hpp"
namespace std {
class container {
	libc::size_t node_size = 0;
	MemoryArena arena;
public:
	void *ptr;

	container(libc::size_t type_size) {
		node_size = type_size;
		ptr = NULL;
		arena = MemoryArena();
	}
	void push() {
	}
};
};
