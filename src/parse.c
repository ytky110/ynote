#include "ynote.h"

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>

YnoteErr parse_note(FILE *fp, YnoteDat *data);
YnoteErr get_notename(const char *word, size_t bufsize, char *notename);
YnoteErr write_noteid(const char *notename, YnoteNote *dest);

YnoteErr parse_cmdline(FILE *fp, YnoteCmd *cmd);
YnoteErr execute_cmd(YnoteCmd cmd, YnoteDat *data);
YnoteErr parse_comment(FILE *fp);

YnoteErr ynote_parse(FILE *fp, YnoteDat *data, YnoteOpt opt)
{
    YnoteErr error = {0};
    YnoteCmd cmd;

    int c;

    while (1)
    {
        #ifdef DEBUG_
        printf("DEBUG: fgetc()\n");
        #endif
        c = fgetc(fp);

        switch (c)
        {
        case '!':
            #ifdef DEBUG_
            printf("DEBUG: parse_cmdline()\n");
            #endif
            error = parse_cmdline(fp, &cmd);
            if (error.status) goto error;
            error = execute_cmd(cmd, data);
            if (error.status) goto error;
            break;
        case '#':
            #ifdef DEBUG_
            printf("DEBUG: parse_comment()\n");
            #endif
            error = parse_comment(fp);
            if (error.status) goto error;
            break;
        /* Skip whitespaces */
        case ' ':
        case '\t':
        case '\n':
            break;
        case EOF:
            if (ferror(fp))
            {
                error.status = YN_ERR_READ;
                error.msgarg = strerror(errno);
            }
            goto error; /* End */
        default:
            #ifdef DEBUG_
            printf("DEBUG: ungetc()\n");
            #endif
            if (ungetc(c, fp) == EOF)
            {
                error.status = YN_ERR_UNGETC;
                error.msgarg = strerror(errno);
                goto error;
            }
            #ifdef DEBUG_
            printf("DEBUG: parse_note()\n");
            #endif
            error = parse_note(fp, data);
            if (error.status) goto error;
            break;
        }
    }

    error:
    return error;
}

YnoteErr parse_note(FILE *fp, YnoteDat *data)
{
    YnoteErr error = {0};
    YnoteDat result = *data;
    YnoteNote note;

    /* static to return when error */
    static char notebuf[YN_NOTEBUF_SIZE];
    char notename[YN_NOTEBUF_SIZE];

    memset(notebuf, 0, sizeof(notebuf));

    error = yn_readword(fp, YN_NOTEBUF_SIZE, notebuf);
    if (error.status)
        goto error;

    error = get_notename(notebuf, YN_NOTEBUF_SIZE, notename);
    if (error.status)
        goto error;

    #ifdef DEBUG_
    printf("DEBUG: notename: %s\n", notename);
    #endif

    error = write_noteid(notename, &note);
    if (error.status)
        goto error;

    #ifdef DEBUG_
    printf("DEBUG: noteid: %d\n", note.id);
    #endif

    error:
    return error;
}

YnoteErr get_notename(const char *word, size_t bufsize, char *notename)
{
    YnoteErr error = {0};

    int c, i;
    char result[YN_NOTEBUF_SIZE];

    for (i = 0; i < bufsize; i++)
    {
        c = tolower(word[i]);
        if (!yn_is_alpha(c))
        {
            result[i] = '\0';
            break;
        }
        result[i] = c;
    }

    memcpy(notename, result, bufsize);

    return error;
}

YnoteErr write_noteid(const char *notename, YnoteNote *dest)
{
    YnoteErr error = {0};
    enum YnoteNoteID id = YN_NOTE_X;

    if (yn_match("r", notename)
     || yn_match("x", notename))
    {
        id = YN_NOTE_X;
    }
    else if (yn_match("c", notename)
          || yn_match("bis", notename)
          || yn_match("deses", notename))
    {
        id = YN_NOTE_C;
    }
    else if (yn_match("cis", notename)
          || yn_match("des", notename))
    {
        id = YN_NOTE_CIS;
    }
    else if (yn_match("d", notename)
          || yn_match("cisis", notename)
          || yn_match("eses", notename)
          || yn_match("eeses", notename))
    {
        id = YN_NOTE_D;
    }
    else if (yn_match("dis", notename)
          || yn_match("es", notename)
          || yn_match("ees", notename))
    {
        id = YN_NOTE_DIS;
    }
    else if (yn_match("e", notename)
          || yn_match("disis", notename)
          || yn_match("fes", notename))
    {
        id = YN_NOTE_E;
    }
    else if (yn_match("f", notename)
          || yn_match("eis", notename)
          || yn_match("geses", notename))
    {
        id = YN_NOTE_F;
    }
    else if (yn_match("fis", notename)
          || yn_match("ges", notename))
    {
        id = YN_NOTE_FIS;
    }
    else if (yn_match("g", notename)
          || yn_match("fisis", notename)
          || yn_match("ases", notename)
          || yn_match("asas", notename)
          || yn_match("aeses", notename))
    {
        id = YN_NOTE_G;
    }
    else if (yn_match("gis", notename)
          || yn_match("as", notename)
          || yn_match("aes", notename))
    {
        id = YN_NOTE_GIS;
    }
    else if (yn_match("a", notename)
          || yn_match("gisis", notename)
          || yn_match("beses", notename))
    {
        id = YN_NOTE_A;
    }
    else if (yn_match("ais", notename)
          || yn_match("bes", notename))
    {
        id = YN_NOTE_AIS;
    }
    else if (yn_match("b", notename)
          || yn_match("aisis", notename)
          || yn_match("ces", notename))
    {
        id = YN_NOTE_B;
    }
    else
    {
        error.status = YN_ERR_UNKNOWN_NOTE;
        error.msgarg = notename;
        goto error;
    }

    dest->id = id;

    error:
    return error;
}

YnoteErr parse_cmdline(FILE *fp, YnoteCmd *cmd)
{
    YnoteErr error = {0};

    return error;
}

YnoteErr execute_cmd(YnoteCmd cmd, YnoteDat *data)
{
    YnoteErr error = {0};
    return error;
}

YnoteErr parse_comment(FILE *fp)
{
    YnoteErr error = {0};

    int c;

    while (1)
    {
        c = fgetc(fp);
        if (c == EOF)
        {
            if (ferror(fp))
            {
                error.status = YN_ERR_READ;
                error.msgarg = strerror(errno);
            }
            break;
        }

        if (c == '\n')
            break;
    }

    return error;
}
