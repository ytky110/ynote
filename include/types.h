#ifndef YNOTE_TYPES_H_
#define YNOTE_TYPES_H_

#include <stdint.h>
#include <stdio.h>

typedef unsigned int uint;

enum YnoteErrCode
{
    YN_ERR_OK = 0,

    /* need msgarg */
    YN_ERR_BAD_USAGE,
    YN_ERR_UNKNOWN_OPT,
    YN_ERR_INVALID_INT,
    YN_ERR_TOOLONG_WORD,
    YN_ERR_RANGE,

    YN_ERR_UNKNOWN_NOTE,
    YN_ERR_INVALID_OCTAVE,

    YN_ERR_FOPEN,
    YN_ERR_READ,
    YN_ERR_UNGETC,
};

typedef struct YnoteErr_
{
    enum YnoteErrCode status;
    char *msgarg;
    char *filename;
} YnoteErr;

typedef struct YnoteOpt_
{
    uint tempo;
    int verbose;
} YnoteOpt;

enum YnoteNoteID
{
    YN_NOTE_X = 0,
    YN_NOTE_C,
    YN_NOTE_CIS,
    YN_NOTE_D,
    YN_NOTE_DIS,
    YN_NOTE_E,
    YN_NOTE_F,
    YN_NOTE_FIS,
    YN_NOTE_G,
    YN_NOTE_GIS,
    YN_NOTE_A,
    YN_NOTE_AIS,
    YN_NOTE_B,
};

enum YnoteOctave
{
    YN_OCT_1 = -3,
    YN_OCT_2 = -2,
    YN_OCT_3 = -1,
    YN_OCT_4 = 0,
    YN_OCT_5 = 1,
    YN_OCT_6 = 2,
    YN_OCT_7 = 3,
};

#define yn_is_valid_octave(o) (YN_OCT_1 <= o && o <= YN_OCT_7)

typedef struct YnoteNote_
{
    enum YnoteOctave octave;
    uint duration;
    enum YnoteNoteID id;
} YnoteNote;

typedef struct YnoteDat_
{
    YnoteNote *notes;
    uint tempo;
    uint transpose;
} YnoteDat;

enum YnoteCmdID
{
    YN_CMD_TEMPO,
    YN_CMD_TRANSPOSE,
    YN_CMD_TRANSPOSE_WHOLE,
};

typedef struct YnoteCmd_
{
    enum YnoteCmdID id;
    void *arg;
} YnoteCmd;

#endif /* YNOTE_TYPES_H_ */
