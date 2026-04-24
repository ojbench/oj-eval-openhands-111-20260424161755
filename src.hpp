#pragma once //include guard

#undef strtok

char *strtok(char * __restrict str, const char * __restrict delim);


char *strtok(char * __restrict str, const char * __restrict delim) {
    // Static variable to remember the position for subsequent calls
    static char *saved_ptr = nullptr;
    
    // If str is not null, start tokenizing from str
    // Otherwise, continue from saved_ptr
    char *start = (str != nullptr) ? str : saved_ptr;
    
    // If start is null or points to end of string, no more tokens
    if (start == nullptr || *start == '\0') {
        saved_ptr = nullptr;
        return nullptr;
    }
    
    // Skip leading delimiters
    while (*start != '\0') {
        bool is_delim = false;
        for (const char *d = delim; *d != '\0'; ++d) {
            if (*start == *d) {
                is_delim = true;
                break;
            }
        }
        if (!is_delim) break;
        ++start;
    }
    
    // If we reached end of string after skipping delimiters, no token found
    if (*start == '\0') {
        saved_ptr = nullptr;
        return nullptr;
    }
    
    // start now points to the beginning of a token
    char *token = start;
    
    // Find the end of the token (next delimiter or end of string)
    while (*start != '\0') {
        bool is_delim = false;
        for (const char *d = delim; *d != '\0'; ++d) {
            if (*start == *d) {
                is_delim = true;
                break;
            }
        }
        if (is_delim) {
            // Replace delimiter with null terminator
            *start = '\0';
            saved_ptr = start + 1;
            return token;
        }
        ++start;
    }
    
    // Reached end of string
    saved_ptr = nullptr;
    return token;
}

