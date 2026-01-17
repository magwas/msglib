#include <stdint.h>
#include <string.h>
#include <ctype.h>

// Helper to advance past spaces
char* skip_space(char* str) {
    if(*str &&isspace(*str)) str++;
    return str;
}

char* skip_spaces(char* str) {
    while (*str && isspace(*str)) str++;
    return str;
}

// Helper to find next space or end
static char* find_next_space(char* str) {
    while (*str && !isspace(*str)) str++;
    return str;
}

static int parse_num(char* word_start) {
    int value = 0;
    int sign = 1;
    int i = 0;
    
    if (word_start[0] == '-') {
        sign = -1;
        i = 1;
    }
    
    for (; isdigit(word_start[i]); i++) {
        value = value * 10 + (word_start[i] - '0');
    }
    value *= sign;
    return value;
}

// Parse a char type word
static int parse_char_word(char* word_start, int word_len, char** output_ptr, int* parsed_words) {
    int value = parse_num(word_start);
    *((uint8_t*)*output_ptr) = (uint8_t)value;
    *output_ptr += sizeof(uint8_t);
    (*parsed_words)++;
    return 1;
}

// Parse a word type word (16-bit)
static int parse_word_type(char* word_start, int word_len, char** output_ptr, int* parsed_words) {
    int value = parse_num(word_start);
    *((uint16_t*)*output_ptr) = (uint16_t)value;
    *output_ptr += sizeof(uint16_t);
    (*parsed_words)++;
    return 1;
}

// Parse an int type word
static int parse_int_type(char* word_start, int word_len, char** output_ptr, int* parsed_words) {
    int value = parse_num(word_start);
    *((int*)*output_ptr) = value;
    *output_ptr += sizeof(int);
    (*parsed_words)++;
    return 1;
}

// Parse a long type word (64-bit integer) - UPDATED with int64_t
static int parse_long_type(char* word_start, int word_len, char** output_ptr, int* parsed_words) {
    int64_t value = 0;
    int sign = 1;
    int i = 0;
    
    if (word_len > 0 && word_start[0] == '-') {
        sign = -1;
        i = 1;
    }
    
    for (; i < word_len && isdigit(word_start[i]); i++) {
        value = value * 10 + (word_start[i] - '0');
    }
    
    value *= sign;
    *((int64_t*)*output_ptr) = value;
    *output_ptr += sizeof(int64_t);
    (*parsed_words)++;
    return 1;
}

// Parse a float type word
static int parse_float_type(char* word_start, int word_len, char** output_ptr, int* parsed_words) {
    float value = 0.0f;
    float fraction = 0.1f;
    int sign = 1;
    int i = 0;
    int decimal_found = 0;
    
    if (word_len > 0 && word_start[0] == '-') {
        sign = -1;
        i = 1;
    }
    
    for (; i < word_len; i++) {
        if (word_start[i] == '.') {
            decimal_found = 1;
        } else if (isdigit(word_start[i])) {
            if (!decimal_found) {
                value = value * 10.0f + (word_start[i] - '0');
            } else {
                value += (word_start[i] - '0') * fraction;
                fraction *= 0.1f;
            }
        }
    }
    
    value *= sign;
    *((float*)*output_ptr) = value;
    *output_ptr += sizeof(float);
    (*parsed_words)++;
    return 1;
}

// Parse a string type word (null-terminated)
static int parse_string_type(char* word_start, int word_len, char** output_ptr, int* parsed_words) {
    for (int i = 0; i < word_len; i++) {
        *(*output_ptr)++ = word_start[i];
    }
    *(*output_ptr)++ = '\0';
    (*parsed_words)++;
    return 1;
}

// Parse a length-prefixed string type word
static int parse_length_string_type(char* word_start, int word_len, char** output_ptr, int* parsed_words) {
    *(*output_ptr)++ = (uint8_t)word_len;
    for (int i = 0; i < word_len; i++) {
        *(*output_ptr)++ = word_start[i];
    }
    (*parsed_words)++;
    return 1;
}

// Parse a rest-of-input string type (null-terminated)
static int parse_rest_string_type(char* input_start, int input_len, char** output_ptr, int* parsed_words) {
    for (int i = 0; i < input_len; i++) {
        *(*output_ptr)++ = input_start[i];
    }
    *(*output_ptr)++ = '\0';
    (*parsed_words)++;
    return 1;
}

// Parse a rest-of-input length-prefixed string type
static int parse_rest_length_string_type(char* input_start, int input_len, char** output_ptr, int* parsed_words) {
    *(*output_ptr)++ = (uint8_t)input_len;
    for (int i = 0; i < input_len; i++) {
        *(*output_ptr)++ = input_start[i];
    }
    (*parsed_words)++;
    return 1;
}

// Parse a word without constants
static int parse_direct_value(char type, char* word_start, int word_len, char** output_ptr, int* parsed_words) {
    switch (type) {
        case 'c': return parse_char_word(word_start, word_len, output_ptr, parsed_words);
        case 'w': return parse_word_type(word_start, word_len, output_ptr, parsed_words);
        case 'i': return parse_int_type(word_start, word_len, output_ptr, parsed_words);
        case 'l': return parse_long_type(word_start, word_len, output_ptr, parsed_words);
        case 'f': return parse_float_type(word_start, word_len, output_ptr, parsed_words);
        case 's': return parse_string_type(word_start, word_len, output_ptr, parsed_words);
        case 'S': return parse_length_string_type(word_start, word_len, output_ptr, parsed_words);
        case 'a': return parse_rest_string_type(word_start, word_len, output_ptr, parsed_words);
        case 'A': return parse_rest_length_string_type(word_start, word_len, output_ptr, parsed_words);
        default: return 0;
    }
}

// Parse value from a constant (after '=')
static int parse_constant_value(char type, char* val_start, char** output_ptr) {
    int64_t value = 0;
    int sign = 1;
    
    if (*val_start == '-') {
        sign = -1;
        val_start++;
    }
    
    while (*val_start && *val_start != ',' && !isspace(*val_start) && isdigit(*val_start)) {
        value = value * 10 + (*val_start - '0');
        val_start++;
    }
    
    value *= sign;
    
    switch (type) {
        case 'c':
            *((uint8_t*)*output_ptr) = (uint8_t)value;
            *output_ptr += sizeof(uint8_t);
            return 1;
        case 'w':
            *((uint16_t*)*output_ptr) = (uint16_t)value;
            *output_ptr += sizeof(uint16_t);
            return 1;
        case 'i':
            *((int*)*output_ptr) = (int)value;
            *output_ptr += sizeof(int);
            return 1;
        case 'l':
            *((int64_t*)*output_ptr) = value;
            *output_ptr += sizeof(int64_t);
            return 1;
        default:
            return 0;
    }
}

// Try to match a word against constants in the format
static int try_match_constants(char* word_start, int word_len, char** fmt, char type, char** output_ptr, int* parsed_words) {
    char* constants_start = *fmt;
    int matched = 0;
    
    while (*constants_start && !isspace(*constants_start) && !matched) {
        char* const_name_start = constants_start;
        char* const_name_end = constants_start;
        
        while (*const_name_end && *const_name_end != '=' && *const_name_end != ',' && 
               !isspace(*const_name_end)) {
            const_name_end++;
        }
        
        if (*const_name_end == '=') {
            int const_len = const_name_end - const_name_start;
            if (word_len == const_len && strncmp(word_start, const_name_start, const_len) == 0) {
                if (parse_constant_value(type, const_name_end + 1, output_ptr)) {
                    matched = 1;
                    (*parsed_words)++;
                    while (*fmt && *fmt != const_name_end + 1) (*fmt)++;
                    *fmt = const_name_end + 1;
                }
            }
        }
        
        if (!matched) {
            while (*constants_start && *constants_start != ',' && !isspace(*constants_start)) {
                constants_start++;
            }
            if (*constants_start == ',') constants_start++;
        }
    }
    
    return matched;
}

// Process one descriptor in the format string
static int process_descriptor(char** fmt, char* word_start, int word_len, char** input_ptr,
                              char** output_ptr, int* parsed_words, int is_first_format, 
                              int* is_rest_string) {
    
    char type = **fmt;
    (*fmt)++;
    
    if (**fmt && !isspace(**fmt) && **fmt != ',') {
        int matched = try_match_constants(word_start, word_len, fmt, type, output_ptr, parsed_words);
        if (!matched) return 0;
        
        while (**fmt && !isspace(**fmt)) (*fmt)++;
    } else {
        if (!parse_direct_value(type, word_start, word_len, output_ptr, parsed_words)) return 0;
        while (**fmt && !isspace(**fmt)) (*fmt)++;
    }
    
    *input_ptr = word_start + word_len;
    return 1;
}

// Try to parse input with a specific format string
static int try_format_string(char* fmt, char* input, char* output, int fmt_idx) {
    char* input_ptr = input;
    char* output_ptr = output;
    int parsed_words = 0;
    char* word_start;
    char* word_end;
    int word_len;
    
    while (*fmt) {
        fmt = skip_spaces(fmt);
        if (!*fmt) return 0;
        
        // Check if this descriptor is 'a' or 'A' - should consume rest of input
        char next_type = *fmt;
        if (next_type == 'a' || next_type == 'A') {
            // Move past the type specifier
            fmt++;
            
            // For 'a' or 'A', consume the rest of the input from current position
            input_ptr = skip_space(input_ptr);
            if (!*input_ptr) {
                // Empty rest of string - still valid
                word_start = input_ptr;
                word_len = 0;
            } else {
                // Take everything from current position to end
                word_start = input_ptr;
                word_len = strlen(input_ptr);
            }
            
            // Parse the rest string
            if (!parse_direct_value(next_type, word_start, word_len, &output_ptr, &parsed_words)) {
                return 0;
            }
            
            // Advance input pointer to end
            input_ptr += word_len;
            
            // Skip any remaining format characters (should be none)
            fmt = skip_spaces(fmt);
            break;
        }
        
        input_ptr = skip_spaces(input_ptr);
        if (!*input_ptr) return 0;
        
        word_start = input_ptr;
        word_end = find_next_space(input_ptr);
        word_len = word_end - word_start;
        
        if (!process_descriptor(&fmt, word_start, word_len, &input_ptr, 
                               &output_ptr, &parsed_words, fmt_idx == 0, 0)) {
            return 0;
        }
    }
    
    input_ptr = skip_spaces(input_ptr);
    fmt = skip_spaces(fmt);
    
    return (!*input_ptr && !*fmt) ? parsed_words : 0;
}

// Main parsing function
int parseInput(char** formatStrings, char *input, char* outputBuffer) {
    if (!formatStrings || !input || !outputBuffer) return 0;
    
    for (int fmt_idx = 0; formatStrings[fmt_idx] != NULL; fmt_idx++) {
        int result = try_format_string(formatStrings[fmt_idx], input, outputBuffer, fmt_idx);
        if (result > 0) return result;
    }
    
    return 0;
}