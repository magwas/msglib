#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "cmdParser.h"


// Helper to extract value from result buffer based on type
static void extract_value(char type, char** result_ptr, void* value_ptr, int* offset) {
    switch (type) {
        case 'c':
            *((uint8_t*)value_ptr) = *((uint8_t*)*result_ptr);
            *result_ptr += sizeof(uint8_t);
            *offset += sizeof(uint8_t);
            break;
        case 'w':
            *((uint16_t*)value_ptr) = *((uint16_t*)*result_ptr);
            *result_ptr += sizeof(uint16_t);
            *offset += sizeof(uint16_t);
            break;
        case 'i':
            *((int*)value_ptr) = *((int*)*result_ptr);
            *result_ptr += sizeof(int);
            *offset += sizeof(int);
            break;
        case 'f':
            *((float*)value_ptr) = *((float*)*result_ptr);
            *result_ptr += sizeof(float);
            *offset += sizeof(float);
            break;
        case 's': {
            char* str = *result_ptr;
            int len = strlen(str);
            *((char**)value_ptr) = str;
            *result_ptr += len + 1;
            *offset += len + 1;
            break;
        }
        case 'S': {
            uint8_t len = *((uint8_t*)*result_ptr);
            *result_ptr += 1;
            *((char**)value_ptr) = *result_ptr;
            // Store length after the string pointer (need to allocate space)
            int* len_ptr = (int*)((char*)value_ptr + sizeof(char*));
            *len_ptr = len;
            *result_ptr += len;
            *offset += 1 + len;
            break;
        }
        case 'a': {
            char* str = *result_ptr;
            int len = strlen(str);
            *((char**)value_ptr) = str;
            *result_ptr += len + 1;
            *offset += len + 1;
            break;
        }
        case 'A': {
            uint8_t len = *((uint8_t*)*result_ptr);
            *result_ptr += 1;
            *((char**)value_ptr) = *result_ptr;
            // Store length after the string pointer
            int* len_ptr = (int*)((char*)value_ptr + sizeof(char*));
            *len_ptr = len;
            *result_ptr += len;
            *offset += 1 + len;
            break;
        }
    }
}

// Find constant name for a value in format descriptor
static char* find_constant_name(char* descriptor, char type, int value) {
    char* ptr = descriptor;
    
    // Skip type character
    ptr++;
    
    // Look for constants
    while (*ptr && !isspace(*ptr)) {
        char* name_start = ptr;
        char* name_end = ptr;
        
        // Find end of constant name
        while (*name_end && *name_end != '=' && *name_end != ',' && !isspace(*name_end)) {
            name_end++;
        }
        
        if (*name_end == '=') {
            // This is a constant definition
            int const_len = name_end - name_start;
            char* val_start = name_end + 1;
            int const_value = 0;
            
            // Parse constant value
            while (*val_start && *val_start != ',' && !isspace(*val_start)) {
                if (isdigit(*val_start)) {
                    const_value = const_value * 10 + (*val_start - '0');
                }
                val_start++;
            }
            
            if (const_value == value) {
                // Found matching constant
                static char name_buffer[64];
                int len = const_len < 63 ? const_len : 63;
                strncpy(name_buffer, name_start, len);
                name_buffer[len] = '\0';
                return name_buffer;
            }
        }
        
        // Move to next constant or end
        while (*ptr && *ptr != ',' && !isspace(*ptr)) {
            ptr++;
        }
        if (*ptr == ',') ptr++;
    }
    
    return NULL;
}

// Convert value to string representation
static void value_to_string(char type, void* value, char* buffer, int buffer_size) {
    switch (type) {
        case 'c': {
            int8_t val = *((int8_t*)value);
            snprintf(buffer, buffer_size, "%d", val);
            break;
        }
        case 'w': {
            int16_t val = *((int16_t*)value);
            snprintf(buffer, buffer_size, "%d", val);
            break;
        }
        case 'i': {
            int val = *((int*)value);
            snprintf(buffer, buffer_size, "%d", val);
            break;
        }
        case 'f': {
            float val = *((float*)value);
            // Use simpler formatting to avoid precision issues
            snprintf(buffer, buffer_size, "%g", val);
            break;
        }
        case 's': {
            char* str = *((char**)value);
            if (str) {
                snprintf(buffer, buffer_size, "%s", str);
            } else {
                buffer[0] = '\0';
            }
            break;
        }
        case 'S': {
            char* str = *((char**)value);
            int* len_ptr = (int*)((char*)value + sizeof(char*));
            int len = *len_ptr;
            if (str && len > 0) {
                int copy_len = len < buffer_size - 1 ? len : buffer_size - 1;
                strncpy(buffer, str, copy_len);
                buffer[copy_len] = '\0';
            } else {
                buffer[0] = '\0';
            }
            break;
        }
        case 'a': {
            char* str = *((char**)value);
            if (str) {
                snprintf(buffer, buffer_size, "%s", str);
            } else {
                buffer[0] = '\0';
            }
            break;
        }
        case 'A': {
            char* str = *((char**)value);
            int* len_ptr = (int*)((char*)value + sizeof(char*));
            int len = *len_ptr;
            if (str && len > 0) {
                int copy_len = len < buffer_size - 1 ? len : buffer_size - 1;
                strncpy(buffer, str, copy_len);
                buffer[copy_len] = '\0';
            } else {
                buffer[0] = '\0';
            }
            break;
        }
    }
}

// Main reverse function
int reconstructInput(char** formatStrings, char* resultBuffer, char* output) {
    if (!formatStrings || !resultBuffer) {
        return 0;
    }
    // Extract command byte
    uint8_t command = *((uint8_t*)resultBuffer);
    char* result_ptr = resultBuffer + 1;
    int offset = 1;
    
    // Find matching format string
    char* matching_format = NULL;
    for (int i = 0; formatStrings[i] != NULL; i++) {
        char* fmt = formatStrings[i];
        char* ptr = fmt;
        
        // Skip spaces
        ptr = skip_spaces(ptr);
        
        // Parse command descriptor
        char type = *ptr++;
        if (type != 'c') continue;
        
        // Look for command constant
        while (*ptr && !isspace(*ptr)) {
            char* name_start = ptr;
            char* name_end = ptr;
            
            while (*name_end && *name_end != '=' && *name_end != ',' && !isspace(*name_end)) {
                name_end++;
            }
            
            if (*name_end == '=') {
                int const_len = name_end - name_start;
                char* val_start = name_end + 1;
                int const_value = 0;
                
                while (*val_start && *val_start != ',' && !isspace(*val_start)) {
                    if (isdigit(*val_start)) {
                        const_value = const_value * 10 + (*val_start - '0');
                    }
                    val_start++;
                }
                
                if (const_value == command) {
                    matching_format = formatStrings[i];
                    break;
                }
            }
            
            while (*ptr && *ptr != ',' && !isspace(*ptr)) {
                ptr++;
            }
            if (*ptr == ',') ptr++;
        }
        
        if (matching_format) break;
    }
    
    if (!matching_format) {
        return 0;
    }
    
    
    int output_pos = 0;
    
    // Parse the format string and reconstruct
    char* fmt = matching_format;
    
    // Skip command descriptor (we already processed it)
    while (*fmt && !isspace(*fmt)) fmt++;
    fmt = skip_spaces(fmt);
    
    // Add command name
    char* cmd_name = find_constant_name(matching_format, 'c', command);
    if (cmd_name) {
        int len = strlen(cmd_name);
        strcpy(output + output_pos, cmd_name);
        output_pos += len;
    }
    
    // Process remaining format descriptors
    while (*fmt) {
        fmt = skip_spaces(fmt);
        if (!*fmt) break;
        
        char type = *fmt;
        fmt++;
        
        typedef struct {
            char* str;
            int len;
        } string_with_len;

        union {
            uint8_t c_val;
            uint16_t w_val;
            int i_val;
            float f_val;
            char* s_val;
            string_with_len str_with_len;
        } value;
        int old_offset = offset;
        extract_value(type, &result_ptr, &value, &offset);
        // Add space before value
        if (output_pos > 0) {
            output[output_pos++] = ' ';
        }
        
        // Handle special string types
        if (type == 'a' || type == 'A') {
            // These consume the rest of the buffer
            char str_buffer[256];
            value_to_string(type, &value, str_buffer, sizeof(str_buffer));
            
            int len = strlen(str_buffer);
            strcpy(output + output_pos, str_buffer);
            output_pos += len;
            break; // 'a' and 'A' consume the rest
        } else {
            // Check for constants
            char* constant_name = NULL;
            if (type == 'c' || type == 'w' || type == 'i') {
                int int_value;
                if (type == 'c') int_value = value.c_val;
                else if (type == 'w') int_value = value.w_val;
                else int_value = value.i_val;
                
                // Look back at the format string for this descriptor's constants
                char* desc_start = fmt - 1;
                while (desc_start > matching_format && !isspace(*(desc_start - 1))) {
                    desc_start--;
                }
                
                constant_name = find_constant_name(desc_start, type, int_value);
            }
            
            if (constant_name) {
                // Use constant name
                int len = strlen(constant_name);
                strcpy(output + output_pos, constant_name);
                output_pos += len;
            } else {
                // Use value with ?() if needed
                char str_buffer[64];
                value_to_string(type, &value, str_buffer, sizeof(str_buffer));
                
                // Check if this value could be a constant but wasn't found
                int needs_question = 0;
                if (type == 'c' || type == 'w' || type == 'i') {
                    // Look for any constants in this descriptor
                    char* desc_start = fmt - 1;
                    while (desc_start > matching_format && !isspace(*(desc_start - 1))) {
                        desc_start--;
                    }
                    
                    // Check if descriptor has constants
                    char* ptr = desc_start + 1;
                    while (*ptr && !isspace(*ptr)) {
                        if (*ptr == '=') {
                            needs_question = 1;
                            break;
                        }
                        ptr++;
                    }
                }
                
                if (needs_question) {
                    int len = strlen(str_buffer);
                    output[output_pos++] = '?';
                    output[output_pos++] = '(';
                    strcpy(output + output_pos, str_buffer);
                    output_pos += len;
                    output[output_pos++] = ')';
                } else {
                    int len = strlen(str_buffer);
                    strcpy(output + output_pos, str_buffer);
                    output_pos += len;
                }
            }
        }
        
        // Skip constants in format string for this descriptor
        while (*fmt && !isspace(*fmt)) fmt++;
    }
    
    output[output_pos] = '\0';
    
    return output_pos;
}

