#pragma once

#define HEADER_USER 1
#define HEADER_STD 2
#define RES_KEY_DATA 3
#define RES_KEY_FUNC 4

#define SIZE 1024

typedef enum {
    EVENT_PREPROCESSOR_DIRECTIVE,
    EVENT_PREPROCESSOR_KEYWORD,
    EVENT_MULTI_LINE_COMMENT,
    EVENT_SINGLE_LINE_COMMENT,
    EVENT_STRING,
    EVENT_HEADER_FILE,
    EVENT_NULL,
    EVENT_REGULAR_EXP,
    EVENT_NUMERIC_CONSTANT,
    EVENT_RESERVE_KEYWORD,
    EVENT_ASCII_CHAR,
    EVENT_OPERATOR,
    EVENT_IDENTIFIER,
    EVENT_FUNCTION_NAME,
    EVENT_EOF
} EventType;

typedef struct {
    EventType type;
    int property; // Additional property to specify details
    int size;
    char data[SIZE];  // Data associated with the event
} event;

event * get_parser_event(FILE * src);