#include "cformat/test.h"
#include "cgen/string.h"

TEST_MAIN(cgen_string);

    TEST_EQU(length("openCGL"), (size_t)7);
    TEST_EQU(length(NULL), (size_t)0);
    TEST_EQU(equal("same", "same"), true);
    TEST_EQU(equal("same", "other"), false);
    TEST_EQU(equal(NULL, NULL), false);
    TEST_EQU(is_empty(""), true);
    TEST_EQU(is_empty("x"), false);
    TEST_EQU(exist("test", 's'), true);
    TEST_EQU(exist("test", 'z'), false);
    TEST_EQU(sub_exist("testing strings", "strings"), true);
    TEST_EQU(sub_exist("testing strings", "missing"), false);
    TEST_EQU(count("banana", 'a'), (size_t)3);
    TEST_EQU(find("banana", 'n'), (size_t)2);
    TEST_EQU(find("banana", 'z'), (size_t)-1);
    TEST_EQU(compare("equal", "equal"), true);
    TEST_EQU(compare("equal", "equals"), false);
    TEST_EQU(count_char("banana", 'a'), (size_t)3);
    TEST_EQU(count_substr("aaaa", "aa"), (size_t)2);

    char copied[16];
    copy(copied, "copy me");
    TEST_EQU(strcmp(copied, "copy me"), 0);

    cstr text;
    cstr_init(&text);
    cstr_append(&text, "hello");
    cstr_append(&text, " world");
    TEST_EQU(cstr_length(text), (size_t)11);
    TEST_EQU(strcmp(text.data, "hello world"), 0);
    TEST_EQU(cstr_search(text, 'w'), true);
    TEST_EQU(cstr_search_string(text, (char*)"world"), true);

    cstr reversed = cstr_reverse(text);
    TEST_EQU(strcmp(reversed.data, "dlrow olleh"), 0);
    cstr slice = cstr_substring(text, 6, 5);
    TEST_EQU(strcmp(slice.data, "world"), 0);
    cstr upper = cstr_upper(text);
    TEST_EQU(strcmp(upper.data, "HELLO WORLD"), 0);
    cstr lower = cstr_lower(upper);
    TEST_EQU(strcmp(lower.data, "hello world"), 0);

    cstr_insertBE(&text, (char*)"beautiful ", 6);
    TEST_EQU(strcmp(text.data, "hello beautiful world"), 0);
    cstr_free(&lower);
    cstr_free(&upper);
    cstr_free(&slice);
    cstr_free(&reversed);
    cstr_free(&text);

TEST_EXIT(true)