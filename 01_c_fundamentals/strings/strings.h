/**
 * String Manipulation - Interview Practice
 *
 * Implement these WITHOUT using standard library string functions
 * (strlen, strcpy, strcat, strcmp, strstr, etc.) unless noted.
 * This is how interviewers test your pointer and C fundamentals.
 */
#ifndef STRINGS_H
#define STRINGS_H

#include <stddef.h>

/* ---- Basic String Functions (reimplement from scratch) ---- */

/* Return the length of a null-terminated string */
size_t my_strlen(const char *s);

/* Copy src to dst (including '\0'). Return dst. */
char *my_strcpy(char *dst, const char *src);

/*
 * Safe copy: copy at most n-1 chars from src to dst, always null-terminate.
 * Return the length of src (like strlcpy).
 * This is the SAFE version interviewers expect you to know.
 */
size_t my_strlcpy(char *dst, const char *src, size_t n);

/* Compare two strings. Return <0, 0, or >0 like strcmp. */
int my_strcmp(const char *s1, const char *s2);

/* Concatenate src onto dst. Return dst. dst must have enough space. */
char *my_strcat(char *dst, const char *src);

/* Find first occurrence of needle in haystack. Return pointer or NULL. */
char *my_strstr(const char *haystack, const char *needle);

/* ---- Classic Interview Problems ---- */

/* Reverse a string in-place */
void str_reverse(char *s);

/* Reverse words in a string in-place.
 * "hello world" -> "world hello"
 * Hint: reverse entire string, then reverse each word. */
void str_reverse_words(char *s);

/*
 * Convert string to integer (implement atoi).
 * Handle: leading whitespace, +/- sign, overflow (clamp to INT_MAX/INT_MIN).
 * Stop at first non-digit character.
 */
int my_atoi(const char *s);

/*
 * Convert integer to string (implement itoa).
 * Handle negative numbers. buf must be large enough.
 * Return buf.
 */
char *my_itoa(int val, char *buf, int base);

/* Check if two strings are anagrams (same chars, different order).
 * Return 1 if anagrams, 0 if not. Case-sensitive. */
int str_is_anagram(const char *s1, const char *s2);

/* Remove all occurrences of char c from string s, in-place.
 * "hello" remove 'l' -> "heo" */
void str_remove_char(char *s, char c);

/*
 * Check if a string is a valid integer.
 * Valid: "123", "-456", "+789", "0"
 * Invalid: "", "12.3", "abc", "12a3", "+-1"
 */
int str_is_valid_int(const char *s);

/*
 * Compress a string using run-length encoding.
 * "aaabbc" -> "a3b2c1"
 * If compressed is not shorter, return original length (don't compress).
 * Write result to out buffer. Return length of result.
 */
int str_compress(const char *s, char *out, size_t out_size);

#endif /* STRINGS_H */
