#ifndef YNOTE_UTIL_H_
#define YNOTE_UTIL_H_

#include <string.h>

#define yn_is_whitespace(c) (c == ' ' || c == '\n' || c == '\t')
#define yn_is_alpha(c) ('a' <= c && c <= 'z')
#define yn_is_number(c) ('0' <= c && c <= '9')
#define yn_match(str1, str2) (strcmp(str1, str2) == 0)

YnoteErr yn_readword(FILE *fp, size_t bufsize, char *buffer);
YnoteErr yn_readnextword_buf(const char *sbuf, size_t *idx, char *buffer, size_t bufsize);
YnoteErr yn_strtou(const char *number, uint max, uint *result);
YnoteErr yn_getline(FILE *fp, size_t bufsize, char *buffer);

#endif /* YNOTE_UTIL_H_ */
