#ifndef YNOTE_H_
#define YNOTE_H_

#include <stddef.h>
#include <stdint.h>

#define DEBUG_
#define PNAME "ynote"

#define YN_VERSION "v261231"
#define YN_USAGE PNAME " [-tTEMPO] [-v] <path>..."

#define YN_A (440)
#define YN_DEFAULT_TEMPO (120)
#define YN_OCTAVE_1 (-3)
#define YN_DURATION_1 (48)
#define YN_DEFAULT_DURATION (YN_DURATION_1 / 4)

#define YN_MAX_TEMPO (300)

#define YN_NOTEBUF_SIZE ((size_t) 16)
#define STRBUF_SIZE ((size_t) 256)
#define YN_CMDARG_NUMBER ((size_t) 5)

#include "types.h"
#include "util.h"

void ynote_help(void);
void ynote_version(void);

YnoteErr ynote_parse(FILE *fp, YnoteDat *data, YnoteOpt opt);
YnoteErr ynote_play(YnoteDat data, YnoteOpt opt);

#endif /* YNOTE_H_ */
