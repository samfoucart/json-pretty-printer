#ifndef SAM_LEXER_H
#define SAM_LEXER_H

enum sam_json_token_type {
	SAM_JSON_LEFT_CURLY_BRACKET_TOKEN,
	SAM_JSON_RIGHT_CURLY_BRACKET_TOKEN,
	SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN,
	SAM_JSON_RIGHT_SQUARE_BRACKET_TOKEN,
	SAM_JSON_COMMA_TOKEN,
	SAM_JSON_COLON_TOKEN,
	SAM_JSON_STRING_TOKEN,
	SAM_JSON_NUMBER_TOKEN,
	SAM_JSON_TRUE_TOKEN,
	SAM_JSON_FALSE_TOKEN,
	SAM_JSON_NULL_TOKEN,
	SAM_JSON_EOF_TOKEN
};

struct sam_json_single_char_token {
	char character;
};

struct sam_json_string_token {
	int length;
	char* value;
};

struct sam_json_number_token {
	double value;
};

struct sam_json_empty_token {
	char padding; // This will always be garbage
};

union sam_json_token_union {
	struct sam_json_single_char_token single_character;
	struct sam_json_string_token string;
	struct sam_json_number_token number;
	struct sam_json_empty_token empty;
};

typedef struct sam_json_token {
	int line_number;
	int offset;
	int position;
	enum sam_json_token_type token_type;
	union sam_json_token_union token;
} sam_json_token_t;

typedef struct sam_json_lexer {
	sam_json_token_t* tokens;
	int tokens_size;
	int tokens_capacity;

	char* file_content;
	int file_content_size;

	int position;
	int line;
	int offset;	
} sam_json_lexer_t;

void sam_json_tokenize_file(sam_json_lexer_t* lexer);

void sam_json_print_tokens(sam_json_lexer_t* lexer);

sam_json_lexer_t sam_json_create_lexer(char* file_content, int file_content_size);
void sam_json_destroy_lexer(sam_json_lexer_t* lexer);

#endif
