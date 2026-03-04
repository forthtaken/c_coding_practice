/**
 * Test suite for string exercises.
 * Compile: gcc -Wall -Wextra -o test_strings strings.c test_strings.c
 */
#include <stdio.h>
#include <assert.h>
#include <string.h>
#include <limits.h>
#include "strings.h"

#define TEST(name) printf("  %-30s", name)
#define PASS()     printf("[PASS]\n")

static int tests_passed = 0;
static int tests_total = 0;

static void test_my_strlen(void)
{
    TEST("my_strlen");
    assert(my_strlen("") == 0);
    assert(my_strlen("hello") == 5);
    assert(my_strlen("a") == 1);
    PASS(); tests_passed++; tests_total++;
}

static void test_my_strcpy(void)
{
    TEST("my_strcpy");
    char buf[32];
    my_strcpy(buf, "hello");
    assert(strcmp(buf, "hello") == 0);
    my_strcpy(buf, "");
    assert(strcmp(buf, "") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_my_strlcpy(void)
{
    TEST("my_strlcpy");
    char buf[6];
    size_t ret = my_strlcpy(buf, "hello", sizeof(buf));
    assert(ret == 5);
    assert(strcmp(buf, "hello") == 0);

    /* Truncation case */
    ret = my_strlcpy(buf, "hello world", sizeof(buf));
    assert(ret == 11); /* returns full src length */
    assert(strcmp(buf, "hello") == 0); /* truncated to 5 chars + null */
    assert(buf[5] == '\0');

    /* Edge: n=0 should not write anything */
    char buf2[1] = {'X'};
    ret = my_strlcpy(buf2, "test", 0);
    assert(ret == 4);
    assert(buf2[0] == 'X'); /* unchanged */
    PASS(); tests_passed++; tests_total++;
}

static void test_my_strcmp(void)
{
    TEST("my_strcmp");
    assert(my_strcmp("abc", "abc") == 0);
    assert(my_strcmp("abc", "abd") < 0);
    assert(my_strcmp("abd", "abc") > 0);
    assert(my_strcmp("abc", "ab") > 0);
    assert(my_strcmp("", "") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_my_strcat(void)
{
    TEST("my_strcat");
    char buf[32] = "hello";
    my_strcat(buf, " world");
    assert(strcmp(buf, "hello world") == 0);
    my_strcat(buf, "");
    assert(strcmp(buf, "hello world") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_my_strstr(void)
{
    TEST("my_strstr");
    const char *s = "hello world";
    assert(my_strstr(s, "world") == s + 6);
    assert(my_strstr(s, "hello") == s);
    assert(my_strstr(s, "xyz") == NULL);
    assert(my_strstr(s, "") == s);
    assert(my_strstr("", "abc") == NULL);
    PASS(); tests_passed++; tests_total++;
}

static void test_str_reverse(void)
{
    TEST("str_reverse");
    char s1[] = "hello";
    str_reverse(s1);
    assert(strcmp(s1, "olleh") == 0);

    char s2[] = "a";
    str_reverse(s2);
    assert(strcmp(s2, "a") == 0);

    char s3[] = "";
    str_reverse(s3);
    assert(strcmp(s3, "") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_str_reverse_words(void)
{
    TEST("str_reverse_words");
    char s1[] = "hello world";
    str_reverse_words(s1);
    assert(strcmp(s1, "world hello") == 0);

    char s2[] = "the sky is blue";
    str_reverse_words(s2);
    assert(strcmp(s2, "blue is sky the") == 0);

    char s3[] = "single";
    str_reverse_words(s3);
    assert(strcmp(s3, "single") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_my_atoi(void)
{
    TEST("my_atoi");
    assert(my_atoi("42") == 42);
    assert(my_atoi("   -42") == -42);
    assert(my_atoi("+123") == 123);
    assert(my_atoi("4193 with words") == 4193);
    assert(my_atoi("words and 987") == 0);
    assert(my_atoi("") == 0);
    assert(my_atoi("0") == 0);
    /* Overflow tests */
    assert(my_atoi("2147483648") == INT_MAX);
    assert(my_atoi("-2147483649") == INT_MIN);
    PASS(); tests_passed++; tests_total++;
}

static void test_my_itoa(void)
{
    TEST("my_itoa");
    char buf[64];
    assert(strcmp(my_itoa(123, buf, 10), "123") == 0);
    assert(strcmp(my_itoa(-456, buf, 10), "-456") == 0);
    assert(strcmp(my_itoa(0, buf, 10), "0") == 0);
    assert(strcmp(my_itoa(255, buf, 16), "ff") == 0);
    assert(strcmp(my_itoa(10, buf, 2), "1010") == 0);
    assert(strcmp(my_itoa(1, buf, 10), "1") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_str_is_anagram(void)
{
    TEST("str_is_anagram");
    assert(str_is_anagram("listen", "silent") == 1);
    assert(str_is_anagram("hello", "world") == 0);
    assert(str_is_anagram("", "") == 1);
    assert(str_is_anagram("aab", "aba") == 1);
    assert(str_is_anagram("ab", "a") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_str_remove_char(void)
{
    TEST("str_remove_char");
    char s1[] = "hello";
    str_remove_char(s1, 'l');
    assert(strcmp(s1, "heo") == 0);

    char s2[] = "aabbcc";
    str_remove_char(s2, 'b');
    assert(strcmp(s2, "aacc") == 0);

    char s3[] = "test";
    str_remove_char(s3, 'x');
    assert(strcmp(s3, "test") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_str_is_valid_int(void)
{
    TEST("str_is_valid_int");
    assert(str_is_valid_int("123") == 1);
    assert(str_is_valid_int("-456") == 1);
    assert(str_is_valid_int("+789") == 1);
    assert(str_is_valid_int("0") == 1);
    assert(str_is_valid_int("") == 0);
    assert(str_is_valid_int("12.3") == 0);
    assert(str_is_valid_int("abc") == 0);
    assert(str_is_valid_int("12a3") == 0);
    assert(str_is_valid_int("+-1") == 0);
    assert(str_is_valid_int("+") == 0);
    PASS(); tests_passed++; tests_total++;
}

static void test_str_compress(void)
{
    TEST("str_compress");
    char out[64];
    int len = str_compress("aaabbc", out, sizeof(out));
    assert(len == 6);
    assert(strcmp(out, "a3b2c1") == 0);

    len = str_compress("aabcccccaaa", out, sizeof(out));
    assert(strcmp(out, "a2b1c5a3") == 0);
    assert(len == 8);
    PASS(); tests_passed++; tests_total++;
}

int main(void)
{
    printf("\n=== String Manipulation Tests ===\n\n");

    test_my_strlen();
    test_my_strcpy();
    test_my_strlcpy();
    test_my_strcmp();
    test_my_strcat();
    test_my_strstr();
    test_str_reverse();
    test_str_reverse_words();
    test_my_atoi();
    test_my_itoa();
    test_str_is_anagram();
    test_str_remove_char();
    test_str_is_valid_int();
    test_str_compress();

    printf("\nResults: %d/%d tests passed\n\n", tests_passed, tests_total);
    return tests_passed == tests_total ? 0 : 1;
}
