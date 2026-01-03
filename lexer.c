#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"

void handle_single_char_token(sam_json_lexer_t* lexer, char lexeme);
void handle_string_token(sam_json_lexer_t* lexer);
void handle_true_token(sam_json_lexer_t* lexer);
void handle_false_token(sam_json_lexer_t* lexer);
void handle_null_token(sam_json_lexer_t* lexer);
void handle_number_token(sam_json_lexer_t* lexer);
void handle_unexpected_character(sam_json_lexer_t* lexer);
void handle_whitespace(sam_json_lexer_t* lexer);
void handle_new_line(sam_json_lexer_t* lexer);
void ensure_fits(sam_json_lexer_t* lexer);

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

void sam_json_tokenize_file(sam_json_lexer_t* lexer) {
	while (lexer->position < lexer->file_content_size) {
		char current = lexer->file_content[lexer->position];
		printf("{\"method\": \"sam_json_tokenize_file\", \"lexer->position\": %d, \"current\": \"%c\"}\n", lexer->position, current);
		switch (current) {
			case '{':
			case '}':
			case '[':
			case ']':
			case ',':
			case ':':
				handle_single_char_token(lexer, current);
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
				if (current == '-' || (current >= '0' && current <= '9')) {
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

void handle_single_char_token(sam_json_lexer_t* lexer, char lexeme) {
	ensure_fits(lexer);
	lexer->tokens[lexer->tokens_size].line_number = lexer->line;
	lexer->tokens[lexer->tokens_size].offset = lexer->offset;
	lexer->tokens[lexer->tokens_size].position = lexer->position;
	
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

	lexer->offset = lexer->offset + 1;
	lexer->position = lexer->position + 1;
}

void handle_string_token(sam_json_lexer_t* lexer) {
	assert(lexer != NULL);
}

void handle_true_token(sam_json_lexer_t* lexer) {
	assert(lexer != NULL);
}

void handle_false_token(sam_json_lexer_t* lexer) {
	assert(lexer != NULL);
}

void handle_null_token(sam_json_lexer_t* lexer) {
	assert(lexer != NULL);
}

void handle_number_token(sam_json_lexer_t* lexer) {
	assert(lexer != NULL);
}

void handle_unexpected_character(sam_json_lexer_t* lexer) {
	assert(lexer != NULL);
}

void handle_whitespace(sam_json_lexer_t* lexer) {
	assert(lexer != NULL);
}

void handle_new_line(sam_json_lexer_t* lexer) {
	// assert(lexer != NULL);
	lexer->line = lexer->line + 1;
	lexer->offset = 0;
	lexer->position = lexer->position + 1;
}
