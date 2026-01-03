#include <stdlib.h>

struct test_struct {
	int first;
	int second;
	char* third;
};

int main() {
	struct test_struct* array = malloc(sizeof(struct test_struct) * 5);
	array[0] = struct test_struct {
		.first = 1,
		.second = 2,
		.third = "hello",
	};
	return 0;
}

