#ifndef YNOTE_H_
#define YNOTE_H_

#include <stddef.h>
#include <stdint.h>

#define DEBUG_
#define PNAME "ynote"

#define YN_VERSION "v260920"
#define YN_USAGE PNAME " [-tTEMPO] [-v] <path>..."

#define YN_A (440)
#define YN_DEFAULT_TEMPO (120)

#define YN_MAX_TEMPO (300)

#define YN_NOTEBUF_SIZE ((size_t) 16)
#define STRBUF_SIZE ((size_t) 256)

#include "types.h"
#include "util.h"

void ynote_help(void);
void ynote_version(void);

YnoteErr ynote_parse(FILE *fp, YnoteDat *data, YnoteOpt opt);
YnoteErr ynote_play(YnoteDat data, YnoteOpt opt);

#endif /* YNOTE_H_ */
