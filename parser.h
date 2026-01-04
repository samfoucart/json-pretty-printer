#ifndef SAM_PARSER_H
#define SAM_PARSER_H

enum sam_json_type {
	SAM_JSON_ROOT_ARRAY,
	SAM_JSON_ROOT_OBJECT
};

enum sam_json_value_type {
	SAM_JSON_STRING,
	SAM_JSON_NUMBER,
	SAM_JSON_OBJECT,
	SAM_JSON_ARRAY,
	SAM_JSON_TRUE,
	SAM_JSON_FALSE,
	SAM_JSON_NULL
};

typedef struct sam_json_object {
	int num_entries;
	struct sam_json_dict_entry* entries;
} sam_json_object_t;

typedef struct sam_json_array {
	int num_values;
	struct sam_json_value_t* values;
} sam_json_array_t;

typedef union sam_json_value_union {
	char* string;
	double number;
	struct sam_json_object object;
	struct sam_json_array array;
	
	char empty_state; // for true, false, and null
} sam_json_value_union_t;

typedef struct sam_json_value {
enum sam_json_value_type value_type;
	union sam_json_value_union value;
} sam_json_value_t;

typedef struct sam_json_dict_entry {
	char* key;
	struct sam_json_value value;
} sam_json_dict_entry_t;

typedef union sam_json_root_union {
	struct sam_json_object object;
	struct sam_json_array array;
} sam_json_root_union_t;

typedef struct sam_json_t {
	enum sam_json_type json_type;
	union sam_json_root_union value;
} sam_json_t;

sam_json_t sam_json_parse(char* file_content, int file_content_size);

void sam_json_pretty_print(sam_json_t json);
#endif
