#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#ifndef size_t
typedef long unsigned size_t;
#endif


typedef struct _pointer_t {
	_pointer_t *prev, *next;
	void *ptr;
	size_t size;
	/* enable|in_use */
	char flags;
} *pointer_t;

class MemoryArena {
	_pointer_t head[20];
	size_t inuse_sz, total_sz;
	size_t n = 20;
	/* these are set automatic */
	int fd;
	int flags;
	int prot;
	char auto_defrag_;
public:

	/**
	* @brief It is 1st function to be called to setup memory arena values
	*/
	void init();

	/** @brief uses both init and heap_as_default */
	void create();

	pointer_t get_head() {
		return head;
	}
	/**
	* @brief Set up flags as heap's default flags
	*/
	void heap_as_default();

	/** sets arena.auto_defrag as you wish, default is true, auto defragmentation is done after each memory free */
	void set_auto_defrag(char auto_defrag) {
		auto_defrag_ = auto_defrag;
	}
	template<class T> T* alloc(size_t size) {
		return (T *)alloc_r(size);
	}

	/** @brief allocate memory in arena */
	void *alloc_r(size_t size);

	void dealloc(void *ptr);

	void auto_defrag();

	void destroy();
};

#endif // !MEMORY_POOL_H
