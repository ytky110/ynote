#ifndef YNOTE_UTIL_H_
#define YNOTE_UTIL_H_

#define yn_is_whitespace(c) (c == ' ' || c == '\n' || c == '\t')
#define yn_is_alpha(c) ('a' <= c && c <= 'z')

YnoteErr yn_readword(YnoteFile file, size_t bufsize, char *buffer);

#endif /* YNOTE_UTIL_H_ */
