#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lexer.h"
#include "parser.h"

int main() {
	// printf("in main\n");

	int file_buffer_size = 2048;
	char* file_content = malloc(file_buffer_size * sizeof(char));
	int content_size = 0;

	file_content[0] = '\0';

	int read_buffer_size = 2048;
	char* read_buffer = malloc(read_buffer_size * sizeof(char));

	while (fgets(read_buffer, read_buffer_size, stdin)) {
		// puts(read_buffer);
		int read_size = strlen(read_buffer);
		// printf("read_size: %d\n", read_size);
		while (content_size + read_size > file_buffer_size) {
			file_buffer_size = file_buffer_size * 2;
			file_content = realloc(file_content, file_buffer_size * sizeof(char));
		}
		// printf("before: %s\n", file_content);
		strcat(file_content, read_buffer);
		// printf("after: %s\n", file_content);
		content_size = content_size + read_size;
		// printf("content_size: %d\n", content_size);
	}

	puts(file_content);

	// sam_json_lexer_t lexer = sam_json_create_lexer(file_content, content_size);
	// sam_json_tokenize_file(&lexer);
	
	// sam_json_print_tokens(&lexer);
	
	sam_json_parse(file_content, content_size);

	// printf("lexer->tokens_size: %d\n", lexer.tokens_size);

	// sam_json_destroy_lexer(&lexer);

	free(file_content);
	free(read_buffer);

	return 0;
}

