#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"

void handle_single_char_token(sam_json_lexer_t* lexer);
void handle_string_token(sam_json_lexer_t* lexer);
void handle_true_token(sam_json_lexer_t* lexer);
void handle_false_token(sam_json_lexer_t* lexer);
void handle_null_token(sam_json_lexer_t* lexer);
void handle_number_token(sam_json_lexer_t* lexer);
void handle_unexpected_character(sam_json_lexer_t* lexer);
void handle_whitespace(sam_json_lexer_t* lexer);
void handle_new_line(sam_json_lexer_t* lexer);
void ensure_fits(sam_json_lexer_t* lexer);
char* get_token_type_string(enum sam_json_token_type token_type);
bool expect(sam_json_lexer_t* lexer, char expected);
char consume(sam_json_lexer_t* lexer);
char peek(sam_json_lexer_t* lexer);
bool eof(sam_json_lexer_t* lexer);

sam_json_lexer_t sam_json_create_lexer(char* file_content, int file_content_size) {
	sam_json_lexer_t lexer = {
		.tokens = NULL,
		.tokens_size = 0,
		.tokens_capacity = 0,

		.file_content = file_content,
		.file_content_size = file_content_size,

		.position = 0,
		.line = 0,
		.offset = 0
	};

	ensure_fits(&lexer);
	
	return lexer;
}

void sam_json_destroy_lexer(sam_json_lexer_t* lexer) {
	if (lexer->tokens != NULL) {
		// TODO: Free Tokens
		free(lexer->tokens);
	}

	lexer->tokens_size = 0;
	lexer->tokens_capacity = 0;
	lexer->position = 0;
	lexer->line = 0;
	lexer->offset = 0;

	lexer->file_content = NULL;
	lexer->file_content_size = 0;
}

char* get_token_type_string(enum sam_json_token_type token_type) {
	switch (token_type) {
		case SAM_JSON_LEFT_CURLY_BRACKET_TOKEN:
			return "LEFT_CURLY_BRACKET";
		case SAM_JSON_RIGHT_CURLY_BRACKET_TOKEN:
			return "RIGHT_CURLY_BRACKET";
		case SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN:
			return "LEFT_SQUARE_BRACKET";
		case SAM_JSON_RIGHT_SQUARE_BRACKET_TOKEN:
			return "RIGHT_SQUARE_BRACKET";
		case SAM_JSON_COMMA_TOKEN:
			return "COMMA";
		case SAM_JSON_COLON_TOKEN:
			return "COLON";
		case SAM_JSON_STRING_TOKEN:
			return "STRING";
		case SAM_JSON_NUMBER_TOKEN:
			return "NUMBER";
		case SAM_JSON_TRUE_TOKEN:
			return "TRUE";
		case SAM_JSON_FALSE_TOKEN:
			return "FALSE";
		case SAM_JSON_NULL_TOKEN:
			return "NULL";
		default:
			return "UNKNOWN_TOKEN";
	}
}

void sam_json_print_tokens(sam_json_lexer_t* lexer) {
	printf("{\n\t\"tokens\": [\n");
	if (lexer->tokens_size > 0) {
		char* token_type = get_token_type_string(lexer->tokens[0].token_type);

		printf(
			"\t\t{\n\t\t\t\"line_number\": %d,\n\t\t\t\"offset\": %d,\n\t\t\t\"position\": %d,\n\t\t\t\"token_type\": \"%s\"\n\t\t}",
			lexer->tokens[0].line_number,
			lexer->tokens[0].offset,
			lexer->tokens[0].position,
			token_type
		);
	}

	for (int i = 1; i < lexer->tokens_size; ++i) {
		char* token_type = get_token_type_string(lexer->tokens[i].token_type);
		printf(
			",\n\t\t{\n\t\t\t\"line_number\": %d,\n\t\t\t\"offset\": %d,\n\t\t\t\"position\": %d,\n\t\t\t\"token_type\": \"%s\"\n\t\t}",
			lexer->tokens[i].line_number,
			lexer->tokens[i].offset,
			lexer->tokens[i].position,
			token_type
		);
	}

	printf("\n\t]\n}\n");
}

void sam_json_tokenize_file(sam_json_lexer_t* lexer) {
	while (lexer->position < lexer->file_content_size) {
		char current = lexer->file_content[lexer->position];
		// printf("{\"method\": \"sam_json_tokenize_file\", \"lexer->position\": %d, \"current\": \"%c\"}\n", lexer->position, current);
		switch (current) {
			case '{':
			case '}':
			case '[':
			case ']':
			case ',':
			case ':':
				handle_single_char_token(lexer);
				break;
			case '"':
				handle_string_token(lexer);
				break;
			case 't':
				handle_true_token(lexer);
				break;
			case 'f':
				handle_false_token(lexer);
				break;
			case 'n':
				handle_null_token(lexer);
				break;
			default:
				if (current == '-' || (current >= '0' && current <= '9') || current == '.') {
					handle_number_token(lexer);
				} else if(current == '\n') {
					handle_new_line(lexer);
				} else if (current == ' ' || current == '\t' || current == '\r') {
					handle_whitespace(lexer);
				} else {
					handle_unexpected_character(lexer);
				}
				break;
		}
	}
}

void ensure_fits(sam_json_lexer_t* lexer) {
	if (lexer->tokens == NULL) {
		lexer->tokens_capacity = 128;
		lexer->tokens = malloc(lexer->tokens_capacity * sizeof(sam_json_token_t));
	}

	if (lexer->tokens_size == lexer->tokens_capacity) {
		lexer->tokens_capacity = lexer->tokens_capacity * 2;
		lexer->tokens = realloc(lexer->tokens, lexer->tokens_capacity * sizeof(sam_json_token_t));
	}
}

void handle_single_char_token(sam_json_lexer_t* lexer) {
	if (eof(lexer)) {
		return; // Invalid State
	}

	int start_line = lexer->line;
	int start_offset = lexer->offset;
	int start_position = lexer->position;

	char lexeme = consume(lexer);

	ensure_fits(lexer);
	lexer->tokens[lexer->tokens_size].line_number = start_line;
	lexer->tokens[lexer->tokens_size].offset = start_offset;
	lexer->tokens[lexer->tokens_size].position = start_position;
	
	switch (lexeme) {
		case '{':
			lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_LEFT_CURLY_BRACKET_TOKEN;
			break;
		case '}':
			lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_RIGHT_CURLY_BRACKET_TOKEN;
			break;
		case '[':
			lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN;
			break;
		case ']':
			lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_RIGHT_SQUARE_BRACKET_TOKEN;
			break;
		case ',':
			lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_COMMA_TOKEN;
			break;
		case ':':
			lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_COLON_TOKEN;
			break;
		default:
			return; // Invalid State
	}

	lexer->tokens[lexer->tokens_size].token.single_character.character = lexeme;

	lexer->tokens_size = lexer->tokens_size + 1;
}

bool expect(sam_json_lexer_t* lexer, char expected) {
	if (lexer->position >= lexer->file_content_size) {
		return false;
	}

	if (lexer->file_content[lexer->position] == expected) {
		lexer->position = lexer->position + 1;
		if (expected == '\n') {
			lexer->offset = 0;
			lexer->line = lexer->line + 1;
		} else {
			lexer->offset = lexer->offset + 1;
		}
		return true;
	}

	return false;
}

char consume(sam_json_lexer_t* lexer) {
	if (lexer->position >= lexer->file_content_size) {
		return '\0';
	}
	
	char lexeme = lexer->file_content[lexer->position];

	lexer->position = lexer->position + 1;
	if (lexeme == '\n') {
		lexer->offset = 0;
		lexer->line = lexer->line + 1;
	} else {
		lexer->offset = lexer->offset + 1;
	}

	return lexeme;
}

char peek(sam_json_lexer_t* lexer) {
	if (lexer->position >= lexer->file_content_size) {
		return '\0';
	}
	
	char lexeme = lexer->file_content[lexer->position];
	return lexeme;
}

bool eof(sam_json_lexer_t* lexer) {
	return lexer->position >= lexer->file_content_size;
}

void handle_string_token(sam_json_lexer_t* lexer) {
	if (!expect(lexer, '"')) {
		return; // Invalid State
	}

	int start = lexer->position;
	int start_line = lexer->line;
	int start_offset = lexer->offset;

	while (!eof(lexer) && lexer->file_content[lexer->position] != '"') {
		consume(lexer);
	}

	int end = lexer->position;

	if (!expect(lexer,'"')) {
		return; // Invalid State
	}

	
	ensure_fits(lexer);
	lexer->tokens[lexer->tokens_size].line_number = start_line;
	lexer->tokens[lexer->tokens_size].offset = start_offset;
	lexer->tokens[lexer->tokens_size].position = start;
	
	lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_STRING_TOKEN;

	lexer->tokens[lexer->tokens_size].token.string.length = end - start + 1;

	char* value = malloc((end - start + 1 + 1) * sizeof(char));
	for (int i = start; i <= end; ++i) {
		value[i - start] = lexer->file_content[i];
	}
	value[end - start + 1] = '\0';
	lexer->tokens[lexer->tokens_size].token.string.value = value;

	lexer->tokens_size = lexer->tokens_size + 1;
}

void handle_true_token(sam_json_lexer_t* lexer) {
	int start = lexer->position;
	int start_line = lexer->line;
	int start_offset = lexer->offset;

	if (!expect(lexer, 't')) {
		return;
	}

	if (!expect(lexer, 'r')) {
		return;
	}

	if (!expect(lexer, 'u')) {
		return;
	}

	if (!expect(lexer, 'e')) {
		return;
	}

	ensure_fits(lexer);
	lexer->tokens[lexer->tokens_size].line_number = start_line;
	lexer->tokens[lexer->tokens_size].offset = start_offset;
	lexer->tokens[lexer->tokens_size].position = start;
	
	lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_TRUE_TOKEN;
	lexer->tokens[lexer->tokens_size].token.empty.padding = '\0';

	lexer->tokens_size = lexer->tokens_size + 1;
}

void handle_false_token(sam_json_lexer_t* lexer) {
	int start = lexer->position;
	int start_line = lexer->line;
	int start_offset = lexer->offset;

	if (!expect(lexer, 'f')) {
		return;
	}

	if (!expect(lexer, 'a')) {
		return;
	}

	if (!expect(lexer, 'l')) {
		return;
	}

	if (!expect(lexer, 's')) {
		return;
	}

	if (!expect(lexer, 'e')) {
		return;
	}

	ensure_fits(lexer);
	lexer->tokens[lexer->tokens_size].line_number = start_line;
	lexer->tokens[lexer->tokens_size].offset = start_offset;
	lexer->tokens[lexer->tokens_size].position = start;
	
	lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_FALSE_TOKEN;
	lexer->tokens[lexer->tokens_size].token.empty.padding = '\0';

	lexer->tokens_size = lexer->tokens_size + 1;
}

void handle_null_token(sam_json_lexer_t* lexer) {
	int start = lexer->position;
	int start_line = lexer->line;
	int start_offset = lexer->offset;

	if (!expect(lexer, 'n')) {
		return;
	}

	if (!expect(lexer, 'u')) {
		return;
	}

	if (!expect(lexer, 'l')) {
		return;
	}

	if (!expect(lexer, 'l')) {
		return;
	}

	ensure_fits(lexer);
	lexer->tokens[lexer->tokens_size].line_number = start_line;
	lexer->tokens[lexer->tokens_size].offset = start_offset;
	lexer->tokens[lexer->tokens_size].position = start;
	
	lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_NULL_TOKEN;
	lexer->tokens[lexer->tokens_size].token.empty.padding = '\0';

	lexer->tokens_size = lexer->tokens_size + 1;
}

void handle_number_token(sam_json_lexer_t* lexer) {
	int start = lexer->position;
	int start_line = lexer->line;
	int start_offset = lexer->offset;
	int end = lexer->position;

	char current_char = consume(lexer);
	bool is_negative = current_char == '-';
	// end = lexer->position - 1;
	// if (current_char == '-') {
		// end = lexer->position;
	// }

	current_char = peek(lexer);
	while ((current_char >= '0' && current_char <= '9') || current_char == '.') {
		end = lexer->position;
		consume(lexer);
		current_char = peek(lexer);
	}
	
	ensure_fits(lexer);
	lexer->tokens[lexer->tokens_size].line_number = start_line;
	lexer->tokens[lexer->tokens_size].offset = start_offset;
	lexer->tokens[lexer->tokens_size].position = start;
	
	lexer->tokens[lexer->tokens_size].token_type = SAM_JSON_NUMBER_TOKEN;

	char* value = malloc((end - start + 1 + 1) * sizeof(char));
	for (int i = start; i <= end; ++i) {
		value[i - start] = lexer->file_content[i];
	}
	value[end - start + 1] = '\0';

	if (end == start && is_negative) {
		value[0] = '0';
	}	

	char* endptr;
	double value_parsed = strtod(value, &endptr);
	lexer->tokens[lexer->tokens_size].token.number.value = value_parsed;

	lexer->tokens_size = lexer->tokens_size + 1;
}

void handle_unexpected_character(sam_json_lexer_t* lexer) {
	lexer->offset = lexer->offset + 1;
	lexer->position = lexer->position + 1;
}

void handle_whitespace(sam_json_lexer_t* lexer) {
	consume(lexer);
}

void handle_new_line(sam_json_lexer_t* lexer) {
	// assert(lexer != NULL);
	// lexer->line = lexer->line + 1;
	// lexer->offset = 0;
	// lexer->position = lexer->position + 1;
	consume(lexer);
}
