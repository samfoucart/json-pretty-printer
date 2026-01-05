#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"
#include "parser.h"

typedef struct json_parser {
	sam_json_token_t* tokens;
	int tokens_size;

	int position;
} json_parser_t;

sam_json_token_t p_peek(json_parser_t* parser);
sam_json_token_t p_consume(json_parser_t* parser);
bool p_expect(json_parser_t* parser, enum sam_json_token_type token_type);
sam_json_t parse(json_parser_t* parser);
json_parser_t create_parser(sam_json_token_t* tokens, int tokens_size);
sam_json_value_t sam_json_parse_json_object(json_parser_t* parser);
sam_json_value_t sam_json_parse_json_array(json_parser_t* parser);
sam_json_value_t sam_json_parse_json_string(json_parser_t* parser);
sam_json_value_t sam_json_parse_json_number(json_parser_t* parser);
sam_json_value_t sam_json_parse_json_true(json_parser_t* parser);
sam_json_value_t sam_json_parse_json_false(json_parser_t* parser);
sam_json_value_t sam_json_parse_json_null(json_parser_t* parser);
void pretty_print_recursive(sam_json_t json, int depth);
void pretty_print_object(sam_json_value_t json, int depth);
void pretty_print_array(sam_json_value_t json, int depth);
void pretty_print_string(sam_json_value_t json);
void pretty_print_number(sam_json_value_t json);
void pretty_print_true();
void pretty_print_false();
void pretty_print_null();

void sam_json_pretty_print(sam_json_t json) {
	if (json.json_type == SAM_JSON_ROOT_OBJECT) {
		sam_json_value_t value = {
			.value_type = SAM_JSON_OBJECT,
			.value = {
				.object = json.value.object
			}
		};

		pretty_print_object(value, 0);
	}

	if (json.json_type == SAM_JSON_ROOT_ARRAY) {
		sam_json_value_t value = {
			.value_type = SAM_JSON_ARRAY,
			.value = {
				.array = json.value.array
			}
		};

		pretty_print_array(value, 0);
	}
	printf("\n");
}

void pretty_print(sam_json_value_t json, int depth) {
	switch (json.value_type) {
		case SAM_JSON_OBJECT:
			pretty_print_object(json, depth);
			break;
		case SAM_JSON_ARRAY:
			pretty_print_array(json, depth);
			break;
		case SAM_JSON_STRING:
			pretty_print_string(json);
			break;
		case SAM_JSON_NUMBER:
			pretty_print_number(json);
			break;
		case SAM_JSON_TRUE:
			pretty_print_true(json);
			break;
		case SAM_JSON_FALSE:
			pretty_print_false(json);
			break;
		case SAM_JSON_NULL:
			pretty_print_null(json);
			break;
		default:
			return;
	}

}

void pretty_print_object(sam_json_value_t json, int depth) {
	// for (int i = 0; i < depth; ++i) {
		// printf("  ");
	// }

	printf("{\n");

	if (json.value.object.num_entries > 0) {
		for (int i = 0; i < depth + 1; ++i) {
			printf("  ");
		}
		printf("\"%s\": ", json.value.object.entries[0].key);
		pretty_print(json.value.object.entries[0].value, depth + 1);
	}

	for (int entry = 1; entry < json.value.object.num_entries; ++entry) {
		printf(",\n");
		for (int i = 0; i < depth + 1; ++i) {
			printf("  ");
		}
		printf("\"%s\": ", json.value.object.entries[entry].key);
		pretty_print(json.value.object.entries[entry].value, depth + 1);
	}

	printf("\n");

	for (int i = 0; i < depth; ++i) {
		printf("  ");
	}

	printf("}");
}

void pretty_print_array(sam_json_value_t json, int depth) {
	// for (int i = 0; i < depth; ++i) {
		// printf("  ");
	// }

	printf("[\n");

	if (json.value.array.num_values > 0) {
		for (int i = 0; i < depth + 1; ++i) {
			printf("  ");
		}
		pretty_print(json.value.array.values[0], depth + 1);
	}

	for (int entry = 1; entry < json.value.array.num_values; ++entry) {
		printf(",\n");
		for (int i = 0; i < depth + 1; ++i) {
			printf("  ");
		}
		pretty_print(json.value.array.values[entry], depth + 1);
	}

	printf("\n");

	for (int i = 0; i < depth; ++i) {
		printf("  ");
	}

	printf("]");
}

void pretty_print_string(sam_json_value_t json) {
	printf("\"%s\"", json.value.string);
}

void pretty_print_number(sam_json_value_t json) {
	printf("\x1b[38;2;123,200,255m%f\x1b[0m", json.value.number);
}

void pretty_print_true() {
	printf("\x1b[38;2;200,200,255mtrue\x1b[0m");
}

void pretty_print_false() {
	printf("\x1b[38;2;200,200,1mfalse\x1b[0m");
}

void pretty_print_null() {
	printf("null");
}

sam_json_t sam_json_parse(char* content, int content_size) {
	sam_json_lexer_t lexer = sam_json_create_lexer(content, content_size);
	sam_json_tokenize_file(&lexer);
	// sam_json_print_tokens(&lexer);

	json_parser_t parser = create_parser(lexer.tokens, lexer.tokens_size);
	sam_json_t result = parse(&parser);
	
	sam_json_pretty_print(result);
	
	// TODO: destroy_parser(&parser);

	sam_json_destroy_lexer(&lexer);

	return result;
}

json_parser_t create_parser(sam_json_token_t* tokens, int tokens_size) {
	json_parser_t parser = {
		.tokens = tokens,
		.tokens_size = tokens_size,
		.position = 0
	};

	return parser;
}


sam_json_t parse(json_parser_t* parser) {
	sam_json_token_t root = p_peek(parser);

	// assert(root.token_type == SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN || root.token_type == SAM_JSON_LEFT_CURLY_BRACKET_TOKEN);

	if (root.token_type == SAM_JSON_LEFT_CURLY_BRACKET_TOKEN) {
		// printf("\"method\": \"parse\", \"message\": \"found square bracket\"");
		sam_json_value_t object_output = sam_json_parse_json_object(parser);

		sam_json_t testthing = {
			.json_type = SAM_JSON_ROOT_OBJECT,
			.value = {
				.object = object_output.value.object
			}
		};

		return testthing;
	}

	if (root.token_type == SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN) {
		sam_json_value_t value = sam_json_parse_json_array(parser);
		sam_json_t result = {
			.json_type = SAM_JSON_ROOT_ARRAY,
			.value = {
				.array = value.value.array
			}
		};

		return result;
	}

	sam_json_t result = {
		.json_type = SAM_JSON_ROOT_OBJECT,
		.value = {
			.object = {
				.num_entries = 0,
				.entries = NULL
			}
		}
	};

	return result;
}

sam_json_value_t sam_json_parse_json_object(json_parser_t* parser) {
	if (!p_expect(parser, SAM_JSON_LEFT_CURLY_BRACKET_TOKEN)) {
		// TODO: better than this
		sam_json_value_t result = {
			.value_type = SAM_JSON_OBJECT,
			.value = {
				.object = {
					.num_entries = 0,
					.entries = NULL
				}
			}
		};

		return result;
	}

	int entries_size = 0;
	int entries_capacity = 4; 
	sam_json_dict_entry_t* entries = malloc(entries_capacity * sizeof(sam_json_dict_entry_t));

	while (p_peek(parser).token_type == SAM_JSON_STRING_TOKEN) {
		if (entries_size >= entries_capacity) {
			entries_capacity = entries_capacity * 2;
			entries = realloc(entries, entries_capacity * sizeof(sam_json_dict_entry_t));
		}

		sam_json_token_t key_token = p_consume(parser);

		int old_key_length = key_token.token.string.length;
		char* old_key = key_token.token.string.value;

		char* key = malloc((old_key_length + 1) * sizeof(char));
		for (int i = 0; i < old_key_length; ++i) {
			key[i] = old_key[i];
		}
		key[old_key_length] = '\0';

		if (!p_expect(parser, SAM_JSON_COLON_TOKEN)) {
			sam_json_value_t result = {
				.value_type = SAM_JSON_OBJECT,
				.value = {
					.object = {
						.num_entries = 0,
						.entries = NULL
					}
				}
			};

			return result;
		}

		sam_json_token_t value_token = p_peek(parser);
		switch (value_token.token_type) {
			case SAM_JSON_STRING_TOKEN:

				sam_json_value_t value_string = sam_json_parse_json_string(parser);

				sam_json_dict_entry_t str_entry = {
					.key = key,
					.value = value_string
				};

				entries[entries_size] = str_entry;
				++entries_size;
				
				break;
			case SAM_JSON_NUMBER_TOKEN:
				sam_json_value_t value_number = sam_json_parse_json_number(parser);

				sam_json_dict_entry_t number_entry = {
					.key = key,
					.value = value_number
				};

				entries[entries_size] = number_entry;
				++entries_size;
				
				break;
			case SAM_JSON_TRUE_TOKEN:
				sam_json_value_t value_true = sam_json_parse_json_true(parser);

				sam_json_dict_entry_t true_entry = {
					.key = key,
					.value = value_true
				};

				entries[entries_size] = true_entry;
				++entries_size;
				
				break;
			case SAM_JSON_FALSE_TOKEN:
				sam_json_value_t value_false = sam_json_parse_json_false(parser);

				sam_json_dict_entry_t false_entry = {
					.key = key,
					.value = value_false
				};

				entries[entries_size] = false_entry;
				++entries_size;
				
				break;
			case SAM_JSON_NULL_TOKEN:
				sam_json_value_t value_null = sam_json_parse_json_null(parser);

				sam_json_dict_entry_t null_entry = {
					.key = key,
					.value = value_null
				};

				entries[entries_size] = null_entry;
				++entries_size;
				
				break;
			case SAM_JSON_LEFT_CURLY_BRACKET_TOKEN:
				sam_json_value_t obj_value = sam_json_parse_json_object(parser);

				sam_json_dict_entry_t obj_entry = {
					.key = key,
					.value = obj_value
				};

				entries[entries_size] = obj_entry;
				++entries_size;
				break;
			case SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN:
				sam_json_value_t arr_value = sam_json_parse_json_array(parser);

				sam_json_dict_entry_t arr_entry = {
					.key = key,
					.value = arr_value
				};

				entries[entries_size] = arr_entry;
				++entries_size;
				break;
			default:
				sam_json_value_t result = {
					.value_type = SAM_JSON_OBJECT,
					.value = {
						.object = {
							.num_entries = 0,
							.entries = NULL
						}
					}
				};

				return result;

		}


		if (p_peek(parser).token_type == SAM_JSON_COMMA_TOKEN) {
			// TODO: require commas
			p_consume(parser);
		}
	}

	if (!p_expect(parser, SAM_JSON_RIGHT_CURLY_BRACKET_TOKEN)) {
		// TODO: better than this
		sam_json_value_t result = {
			.value_type = SAM_JSON_OBJECT,
			.value = {
				.object = {
					.num_entries = 0,
					.entries = NULL
				}
			}
		};

		return result;
	}

	sam_json_value_t result = {
		.value_type = SAM_JSON_OBJECT,
		.value = {
			.object = {
				.num_entries = entries_size,
				.entries = entries
			}
		}
	};

	return result;
}

sam_json_value_t sam_json_parse_json_array(json_parser_t* parser) {
	if (!p_expect(parser, SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN)) {
		// TODO: better than this
		sam_json_value_t result = {
			.value_type = SAM_JSON_ARRAY,
			.value = {
				.array = {
					.num_values = 0,
					.values = NULL
				}
			}
		};

		return result;
	}

	int values_size = 0;
	int values_capacity = 4; 
	sam_json_value_t* values = malloc(values_capacity * sizeof(sam_json_value_t));

	sam_json_token_t current_token = p_peek(parser);
	enum sam_json_token_type current_type = current_token.token_type;
	while (current_type == SAM_JSON_STRING_TOKEN
	       || current_type == SAM_JSON_NUMBER_TOKEN
	       || current_type == SAM_JSON_TRUE_TOKEN
	       || current_type == SAM_JSON_FALSE_TOKEN
	       || current_type == SAM_JSON_NULL_TOKEN
	       || current_type == SAM_JSON_LEFT_CURLY_BRACKET_TOKEN
	       || current_type == SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN) {

		if (values_size >= values_capacity) {
			values_capacity = values_capacity * 2;
			values = realloc(values, values_capacity * sizeof(sam_json_value_t));
		}

		switch (current_type) {
			case SAM_JSON_STRING_TOKEN:

				sam_json_value_t value_string = sam_json_parse_json_string(parser);

				values[values_size] = value_string;
				++values_size;
				
				break;
			case SAM_JSON_NUMBER_TOKEN:
				sam_json_value_t value_number = sam_json_parse_json_number(parser);

				values[values_size] = value_number;
				++values_size;
				
				break;
			case SAM_JSON_TRUE_TOKEN:
				sam_json_value_t value_true = sam_json_parse_json_true(parser);

				values[values_size] = value_true;
				++values_size;
				
				break;
			case SAM_JSON_FALSE_TOKEN:
				sam_json_value_t value_false = sam_json_parse_json_false(parser);

				values[values_size] = value_false;
				++values_size;
				
				break;
			case SAM_JSON_NULL_TOKEN:
				sam_json_value_t value_null = sam_json_parse_json_null(parser);

				values[values_size] = value_null;
				++values_size;
				
				break;
			case SAM_JSON_LEFT_CURLY_BRACKET_TOKEN:
				sam_json_value_t value_object = sam_json_parse_json_object(parser);

				values[values_size] = value_object;
				++values_size;
				break;
			case SAM_JSON_LEFT_SQUARE_BRACKET_TOKEN:
				sam_json_value_t value_array = sam_json_parse_json_array(parser);

				values[values_size] = value_array;
				++values_size;
				break;
			default:
				sam_json_value_t result = {
					.value_type = SAM_JSON_ARRAY,
					.value = {
						.array = {
							.num_values = 0,
							.values = NULL
						}
					}
				};

				return result;

		}


		if (p_peek(parser).token_type == SAM_JSON_COMMA_TOKEN) {
			// TODO: require commas
			p_consume(parser);
		}

		current_token = p_peek(parser);
		current_type = current_token.token_type;
	}

	if (!p_expect(parser, SAM_JSON_RIGHT_SQUARE_BRACKET_TOKEN)) {
		// TODO: better than this
		sam_json_value_t result = {
			.value_type = SAM_JSON_ARRAY,
			.value = {
				.array = {
					.num_values = 0,
					.values = NULL
				}
			}
		};

		return result;
	}

	sam_json_value_t result = {
		.value_type = SAM_JSON_ARRAY,
		.value = {
			.array = {
				.num_values = values_size,
				.values = values 
			}
		}
	};

	return result;
}

sam_json_value_t sam_json_parse_json_string(json_parser_t* parser) {
	sam_json_token_t value_token = p_consume(parser);

	int old_value_length = value_token.token.string.length;
	char* old_value = value_token.token.string.value;

	char* value_string = malloc((old_value_length + 1) * sizeof(char));
	for (int i = 0; i < old_value_length; ++i) {
		value_string[i] = old_value[i];
	}
	value_string[old_value_length] = '\0';

	sam_json_value_t result = {
		.value_type = SAM_JSON_STRING,
		.value = {
			.string = value_string
		}
	};

	return result;
}

sam_json_value_t sam_json_parse_json_number(json_parser_t* parser) {
	sam_json_token_t value_token = p_consume(parser);

	double number_value = value_token.token.number.value;

	sam_json_value_t result = {
		.value_type = SAM_JSON_NUMBER,
		.value = {
			.number = number_value
		}
	};

	return result;
}

sam_json_value_t sam_json_parse_json_true(json_parser_t* parser) {
	p_consume(parser);

	sam_json_value_t result = {
		.value_type = SAM_JSON_TRUE,
		.value = {
			.empty_state = '\0' 
		}
	};

	return result;
}

sam_json_value_t sam_json_parse_json_false(json_parser_t* parser) {
	p_consume(parser);

	sam_json_value_t result = {
		.value_type = SAM_JSON_FALSE,
		.value = {
			.empty_state = '\0' 
		}
	};

	return result;
}

sam_json_value_t sam_json_parse_json_null(json_parser_t* parser) {
	p_consume(parser);

	sam_json_value_t result = {
		.value_type = SAM_JSON_NULL,
		.value = {
			.empty_state = '\0' 
		}
	};

	return result;
}

sam_json_token_t p_consume(json_parser_t* parser) {
	if (parser->position >= parser->tokens_size) {
		sam_json_token_t result = {
			.line_number = 0,
			.offset = 0,
			.position = 0,
			.token_type = SAM_JSON_EOF_TOKEN,
			.token = {
				.empty = {
					.padding = '\0'
				}
			}
		};

		return result;
	}

	sam_json_token_t result = parser->tokens[parser->position];
	parser->position = parser->position + 1;
	return result;
}

sam_json_token_t p_peek(json_parser_t* parser) {
	if (parser->position >= parser->tokens_size) {
		sam_json_token_t result = {
			.line_number = 0,
			.offset = 0,
			.position = 0,
			.token_type = SAM_JSON_EOF_TOKEN,
			.token = {
				.empty = {
					.padding = '\0'
				}
			}
		};

		return result;
	}

	sam_json_token_t result = parser->tokens[parser->position];
	return result;
}

bool p_expect(json_parser_t* parser, enum sam_json_token_type token_type) {
	if (parser->position >= parser->tokens_size) {
		return false;
	}

	sam_json_token_t result = parser->tokens[parser->position];
	if (result.token_type == token_type) {
		parser->position = parser->position + 1;
		return true;
	}

	return false;
}
