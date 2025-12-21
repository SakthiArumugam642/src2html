#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ev.h"

#define SIZE_OF (sizeof(symbols))
#define SIZE_OP (sizeof(operators))

typedef enum{
    STATE_IDLE,
	STATE_PREPROCESSOR_DIRECTIVE,
	STATE_PREPROCESSOR_KEYWORD,
	STATE_HEADER_FILE,
	STATE_RESERVE_KEYWORD,
	STATE_NUMERIC_CONSTANT,
	STATE_STRING,
	STATE_SINGLE_LINE_COMMENT,
	STATE_MULTI_LINE_COMMENT,
	STATE_ASCII_CHAR,
	STATE_IDENTIFIER
}state_e;

static state_e current_state = STATE_IDLE;
static int in_preprocessor = 0;  // Flag to track if we're in a preprocessor line

static event ev_val;
static int event_index = 0;

static char * key_data[] = {
    "int","float","double","char","long","short","void","unsigned","signed","const",
    "static","struct","union","enum","typedef","extern","register","volatile","auto",""
};

static char * key_func[] = {
    "if","else","switch","case","for","while","do","return","break","continue",
    "goto","sizeof","default",""
};

static char * preprocessor_keywords[] = {
    "include", "define", "ifdef", "ifndef", "endif", "else", "elif", "undef", 
    "pragma", "error", "warning", ""
};

static char operators[] = {'+', '*', '-', '%', '=', '<', '>', '~', '&', ',', '!', '^', '|'};
static char symbols[] = {'(', ')', '{', '}', '[', ']', ';', ':'};

// Check if character can be part of a multi-char operator
static int can_be_operator_continuation(char prev, char curr) {
    // += -= *= /= %= &= |= ^= == != <= >= && || ++ -- << >>
    if(prev == '+' && (curr == '=' || curr == '+')) return 1;
    if(prev == '-' && (curr == '=' || curr == '-' || curr == '>')) return 1;
    if(prev == '*' && curr == '=') return 1;
    if(prev == '/' && curr == '=') return 1;
    if(prev == '%' && curr == '=') return 1;
    if(prev == '=' && curr == '=') return 1;
    if(prev == '!' && curr == '=') return 1;
    if(prev == '<' && (curr == '=' || curr == '<')) return 1;
    if(prev == '>' && (curr == '=' || curr == '>')) return 1;
    if(prev == '&' && (curr == '=' || curr == '&')) return 1;
    if(prev == '|' && (curr == '=' || curr == '|')) return 1;
    if(prev == '^' && curr == '=') return 1;
    return 0;
}

event * state_idle(FILE *fd, int ch);
event * state_single_line_comment(FILE *fd, int ch);
event * state_multi_line_comment(FILE *fd, int ch);
event * state_numeric_constant(FILE *fd, int ch);
event * state_string(FILE *fd, int ch);
event * state_header_file(FILE *fd, int ch);
event * state_ascii_char(FILE *fd, int ch);
event * state_reserve_keyword(FILE *fd, int ch);
event * state_preprocessor_directive(FILE *fd, int ch);
event * state_preprocessor_keyword(FILE *fd, int ch);
event * state_identifier(FILE *fd, int ch);
event * state_single_line_comment(FILE *fd, int ch);
event * state_multi_line_comment(FILE *fd, int ch);
event * state_numeric_constant(FILE *fd, int ch);
event * state_string(FILE *fd, int ch);
event * state_header_file(FILE *fd, int ch);
event * state_ascii_char(FILE *fd, int ch);
event * state_reserve_keyword(FILE *fd, int ch);
event * state_preprocessor_directive(FILE *fd, int ch);
event * state_preprocessor_keyword(FILE *fd, int ch);
event * state_identifier(FILE *fd, int ch);

static int is_operator(char ch){
    for(int i=0;i<SIZE_OP;i++){
        if(ch == operators[i]){
            return 1;
        }
    }
    return 0;
}

static int is_symbol(char ch){
    for(int i=0;i<SIZE_OF;i++){
        if(ch == symbols[i]){
            return 1;
        }
    }
    return 0;
}

static int is_preprocessor_keyword(char *word)
{
	int idx = 0;
	while(*preprocessor_keywords[idx])
	{
		if(strcmp(preprocessor_keywords[idx++], word) == 0)
			return 1;
	}
	return 0;
}

static int is_reserved_keyword(char *word)
{
	int idx = 0;

	/* search for data type reserved keyword */
	while(*key_data[idx])
	{
		if(strcmp(key_data[idx++], word) == 0)
			return RES_KEY_DATA;
	}

	idx = 0; // reset index
	/* search for non data type reserved key word */
	while(*key_func[idx])
	{
		if(strcmp(key_func[idx++], word) == 0)
			return RES_KEY_FUNC;
	}

	return 0; // word did not match, return false
}

static void set_parser_event(state_e s, EventType e, int prop){
    ev_val.data[event_index] = '\0';
    ev_val.size = event_index;
    event_index = 0; 
    current_state = s;
    ev_val.type = e;
    ev_val.property = prop;
}

event * get_parser_event(FILE * fp){
    int ch;
    event * result;
    while((ch = fgetc(fp)) != EOF){
        switch(current_state){
            case STATE_IDLE:
                result = state_idle(fp, ch);
                if(result) return result;
                break;
            case STATE_PREPROCESSOR_DIRECTIVE:
                result = state_preprocessor_directive(fp, ch);
                if(result) return result;
                break;
            case STATE_PREPROCESSOR_KEYWORD:
                result = state_preprocessor_keyword(fp, ch);
                if(result) return result;
                break;
            case STATE_HEADER_FILE:
                result = state_header_file(fp, ch);
                if(result) return result;
                break;
            case STATE_IDENTIFIER:
                result = state_identifier(fp, ch);
                if(result) return result;
                break;
            case STATE_RESERVE_KEYWORD:
                result = state_reserve_keyword(fp, ch);
                if(result) return result;
                break;
            case STATE_NUMERIC_CONSTANT:
                result = state_numeric_constant(fp, ch);
                if(result) return result;
                break;
            case STATE_STRING:
                result = state_string(fp, ch);
                if(result) return result;
                break;
            case STATE_SINGLE_LINE_COMMENT:
                result = state_single_line_comment(fp, ch);
                if(result) return result;
                break;
            case STATE_MULTI_LINE_COMMENT:
                result = state_multi_line_comment(fp, ch);
                if(result) return result;
                break;
            case STATE_ASCII_CHAR:
                result = state_ascii_char(fp, ch);
                if(result) return result;
                break;
            default:
                printf("unknown state\n");
				current_state = STATE_IDLE;
                break;
        }
    }
    
    // EOF reached - handle any pending state
    if(event_index > 0) {
        switch(current_state) {
            case STATE_SINGLE_LINE_COMMENT:
                set_parser_event(STATE_IDLE, EVENT_SINGLE_LINE_COMMENT, 0);
                in_preprocessor = 0;
                return &ev_val;
            case STATE_NUMERIC_CONSTANT:
                set_parser_event(STATE_IDLE, EVENT_NUMERIC_CONSTANT, 0);
                return &ev_val;
            case STATE_IDENTIFIER:
                set_parser_event(STATE_IDLE, EVENT_IDENTIFIER, 0);
                return &ev_val;
            case STATE_RESERVE_KEYWORD:
                ev_val.data[event_index] = '\0';
                int prop = is_reserved_keyword(ev_val.data);
                if(prop){
                    set_parser_event(STATE_IDLE, EVENT_RESERVE_KEYWORD, prop);
                } else {
                    set_parser_event(STATE_IDLE, EVENT_IDENTIFIER, 0);
                }
                return &ev_val;
            case STATE_PREPROCESSOR_KEYWORD:
                set_parser_event(STATE_IDLE, EVENT_PREPROCESSOR_KEYWORD, 0);
                in_preprocessor = 0;
                return &ev_val;
            default:
                set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
                return &ev_val;
        }
    }
    
    // No pending data, return EOF event
    set_parser_event(STATE_IDLE, EVENT_EOF, 0);
    return &ev_val;
}

event * state_idle(FILE *fd, int ch)
{
	int c;
	
	// Check for operators and symbols FIRST
	if((is_operator(ch) || is_symbol(ch))) {
		// Special case: < in preprocessor context means header file
		if(ch == '<' && in_preprocessor) {
			if(event_index) {
				fseek(fd, -1L, SEEK_CUR);
				set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
				return &ev_val;
			}
			current_state = STATE_HEADER_FILE;
			ev_val.data[event_index++] = ch;
			return NULL;
		}
		// Regular operator/symbol handling
		if(event_index) {
			fseek(fd, -1L, SEEK_CUR);
			set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
			return &ev_val;
		}
		
		// Check for multi-character operators
		ev_val.data[event_index++] = ch;
		int next_ch = fgetc(fd);
		if(next_ch != EOF && can_be_operator_continuation(ch, next_ch)) {
			ev_val.data[event_index++] = next_ch;
			set_parser_event(STATE_IDLE, EVENT_OPERATOR, 0);
			return &ev_val;
		} else {
			if(next_ch != EOF) fseek(fd, -1L, SEEK_CUR);
			set_parser_event(STATE_IDLE, EVENT_OPERATOR, 0);
			return &ev_val;
		}
	}
	
	switch(ch)
	{
		case '\'' :
			if(event_index) {
				fseek(fd, -1L, SEEK_CUR);
				set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
				return &ev_val;
			}
			current_state = STATE_ASCII_CHAR;
			ev_val.data[event_index++] = ch;
			break;

		case '/' :
			c = ch;
			if((ch = fgetc(fd)) == '*') {
				if(event_index) {
					fseek(fd, -2L, SEEK_CUR);
					set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
					return &ev_val;
				}
				else {
					current_state = STATE_MULTI_LINE_COMMENT;
					ev_val.data[event_index++] = c;
					ev_val.data[event_index++] = ch;
				}
			}
			else if(ch == '/') {
				if(event_index) {
					fseek(fd, -2L, SEEK_CUR);
					set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
					return &ev_val;
				}
				else {
					current_state = STATE_SINGLE_LINE_COMMENT;
					ev_val.data[event_index++] = c;
					ev_val.data[event_index++] = ch;
				}
			}
			else {
				fseek(fd, -1L, SEEK_CUR);
				if(event_index) {
					fseek(fd, -1L, SEEK_CUR);
					set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
					return &ev_val;
				}
				ev_val.data[event_index++] = c;
				set_parser_event(STATE_IDLE, EVENT_OPERATOR, 0);
				return &ev_val;
			}
			break;
			
		case '#' :
			if(event_index) {
				fseek(fd, -1L, SEEK_CUR);
				set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
				return &ev_val;
			}
			else {
				in_preprocessor = 1;
				ev_val.data[event_index++] = ch;
				set_parser_event(STATE_PREPROCESSOR_DIRECTIVE, EVENT_PREPROCESSOR_DIRECTIVE, 0);
				return &ev_val;
			}
			break;
			
		case '\"' :
			if(event_index) {
				fseek(fd, -1L, SEEK_CUR);
				set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
				return &ev_val;
			}
			else {
				current_state = STATE_STRING;
				ev_val.data[event_index++] = ch;
			}
			break;

		case '0' ... '9' :
			if(event_index) {
				ev_val.data[event_index++] = ch;
			}
			else {
				current_state = STATE_NUMERIC_CONSTANT;
				ev_val.data[event_index++] = ch;
			}
			break;

		case 'a' ... 'z' :
		case 'A' ... 'Z' :
		case '_' :
			if(event_index) {
				ev_val.data[event_index++] = ch;
			}
			else {
				if(in_preprocessor) {
					current_state = STATE_PREPROCESSOR_KEYWORD;
					ev_val.data[event_index++] = ch;
				} else {
					current_state = STATE_RESERVE_KEYWORD;
					ev_val.data[event_index++] = ch;
				}
			}
			break;
			
		case '\n':
			if(in_preprocessor) {
				in_preprocessor = 0;
			}
			if(event_index) {
				fseek(fd, -1L, SEEK_CUR);
				set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
				return &ev_val;
			}
			ev_val.data[event_index++] = ch;
			set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
			return &ev_val;
			
		case ' ':
		case '\t':
			if(event_index) {
				fseek(fd, -1L, SEEK_CUR);
				set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
				return &ev_val;
			}
			ev_val.data[event_index++] = ch;
			set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
			return &ev_val;
			
		default :
			ev_val.data[event_index++] = ch;
			break;
	}

	return NULL;
}

event * state_preprocessor_directive(FILE * fd, int ch)
{
    // After #, whitespace or keyword
    switch(ch) {
        case ' ':
        case '\t':
            ev_val.data[event_index++] = ch;
            set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
            return &ev_val;
        case 'a' ... 'z':
        case 'A' ... 'Z':
        case '_':
            current_state = STATE_PREPROCESSOR_KEYWORD;
            ev_val.data[event_index++] = ch;
            break;
        case '\n':
            in_preprocessor = 0;
            ev_val.data[event_index++] = ch;
            set_parser_event(STATE_IDLE, EVENT_REGULAR_EXP, 0);
            return &ev_val;
        default:
            ev_val.data[event_index++] = ch;
            break;
    }
    return NULL;
}

event * state_preprocessor_keyword(FILE *fd, int ch)
{
    switch(ch){
        case 'a' ... 'z' :
        case 'A' ... 'Z' :
        case '_' :
            ev_val.data[event_index++] = ch;
            break;
        case '<':
            // End preprocessor keyword, start header file
            ev_val.data[event_index] = '\0';
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(STATE_IDLE, EVENT_PREPROCESSOR_KEYWORD, 0);
            return &ev_val;
        default :
            ev_val.data[event_index] = '\0';
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(STATE_IDLE, EVENT_PREPROCESSOR_KEYWORD, 0);
            return &ev_val;
    }
    return NULL;
}

event * state_reserve_keyword(FILE *fd, int ch)
{
    switch(ch){
        case 'a' ... 'z' :
        case 'A' ... 'Z' :
        case '_' :
        case '0' ... '9' :
            ev_val.data[event_index++] = ch;
            break;
        default :
            ev_val.data[event_index] = '\0';
            int prop = is_reserved_keyword(ev_val.data);
            if(prop){
                fseek(fd, -1L, SEEK_CUR);
                set_parser_event(STATE_IDLE, EVENT_RESERVE_KEYWORD, prop);
                return &ev_val;
            }else{
                fseek(fd, -1L, SEEK_CUR);
                set_parser_event(STATE_IDLE, EVENT_IDENTIFIER, 0);
                return &ev_val;
            }
    }
    return NULL;
}

event * state_identifier(FILE *fd, int ch)
{
    switch(ch){
        case 'a' ... 'z' :
        case 'A' ... 'Z' :
        case '_' :
        case '0' ... '9' :
            ev_val.data[event_index++] = ch;
            break;
        default :
            ev_val.data[event_index] = '\0';
            fseek(fd, -1L, SEEK_CUR);
            
            // Check if next non-whitespace character is '(' to detect function call
            int saved_pos = ftell(fd);
            int next_ch;
            while((next_ch = fgetc(fd)) != EOF) {
                if(next_ch == ' ' || next_ch == '\t') continue;
                if(next_ch == '(') {
                    // It's a function call
                    fseek(fd, saved_pos, SEEK_SET);
                    set_parser_event(STATE_IDLE, EVENT_FUNCTION_NAME, 0);
                    return &ev_val;
                }
                break;
            }
            fseek(fd, saved_pos, SEEK_SET);
            
            set_parser_event(STATE_IDLE, EVENT_IDENTIFIER, 0);
            return &ev_val;
    }
    return NULL;
}

event * state_numeric_constant(FILE *fd, int ch)
{
    switch(ch){
        case '0' ... '9' :
        case '.' :
            ev_val.data[event_index++] = ch;
            break;
        default :
            fseek(fd, -1L, SEEK_CUR);
            set_parser_event(STATE_IDLE, EVENT_NUMERIC_CONSTANT, 0);
            return &ev_val;
    }
    return NULL;
}

event * state_string(FILE *fd, int ch)
{
    switch(ch){
        case '\"' :
            ev_val.data[event_index++] = ch;
            set_parser_event(STATE_IDLE, EVENT_STRING, 0);
            return &ev_val;
        default :
            ev_val.data[event_index++] = ch;
            break;
    }
    return NULL;
}

event * state_single_line_comment(FILE *fd, int ch)
{
    switch(ch){
        case '\n' :
            ev_val.data[event_index++] = ch;
            set_parser_event(STATE_IDLE, EVENT_SINGLE_LINE_COMMENT, 0);
            in_preprocessor = 0;
            return &ev_val;
        default :
            ev_val.data[event_index++] = ch;
            break;
    }
    return NULL;
}

event * state_multi_line_comment(FILE *fd, int ch)
{
    static int prev_char = 0;
    // Keep adding everything to the comment buffer until we find */
    ev_val.data[event_index++] = ch;
    
    if(ch == '/' && prev_char == '*'){
        set_parser_event(STATE_IDLE, EVENT_MULTI_LINE_COMMENT, 0);
        prev_char = 0;
        return &ev_val;
    }
    
    prev_char = (ch == '*') ? ch : 0;
    return NULL;
}

event * state_ascii_char(FILE *fd, int ch)
{
    static int escape = 0;

    ev_val.data[event_index++] = ch;

    if (escape) {
        // Current character is escaped, so do not end literal
        escape = 0;
        return NULL;
    }

    if (ch == '\\') {
        // Escape next character
        escape = 1;
        return NULL;
    }

    if (ch == '\'') {
        // Properly closed character literal
        set_parser_event(STATE_IDLE, EVENT_ASCII_CHAR, 0);
        escape = 0;
        return &ev_val;
    }

    return NULL;
}

event * state_header_file(FILE *fd, int ch)
{
    switch(ch){
        case '>' :
            ev_val.data[event_index++] = ch;
            set_parser_event(STATE_IDLE, EVENT_HEADER_FILE, HEADER_STD);
            return &ev_val;
        case '\"' :
            ev_val.data[event_index++] = ch;
            set_parser_event(STATE_IDLE, EVENT_HEADER_FILE, HEADER_USER);
            return &ev_val;
        default :
            ev_val.data[event_index++] = ch;
            break;
    }
    return NULL;
}