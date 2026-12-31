#include "ynote.h"

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <errno.h>

YnoteErr parse_note(FILE *fp, YnoteDat *data);
YnoteErr get_notename(const char *word, int *index, char *notename);
YnoteErr write_noteid(const char *notename, enum YnoteNoteID *id);
YnoteErr get_octave(const char *word, int *index, char *octavebuf);
YnoteErr write_octave(const char *octavebuf, enum YnoteOctave *octave);
YnoteErr get_duration(const char *word, int *index, char *durbuf);
YnoteErr write_duration(const char *durbuf, enum YnoteDuration *duration);

YnoteErr append_note(const YnoteNote note, YnoteDat *data);

YnoteErr parse_cmdline(FILE *fp, YnoteCmd *cmd);
YnoteErr execute_cmd(YnoteCmd *cmd, YnoteDat *data);
YnoteErr parse_comment(FILE *fp);

YnoteErr ynote_parse(FILE *fp, YnoteDat *data, YnoteOpt opt)
{
    YnoteErr error = {0};
    static YnoteCmd cmd;

    int c;

    while (1)
    {
        #ifdef DEBUG_
        printf("\nDEBUG: fgetc()\n");
        #endif
        c = fgetc(fp);

        switch (c)
        {
        case '!':
            #ifdef DEBUG_
            printf("\nDEBUG: parse_cmdline()\n");
            #endif

            error = parse_cmdline(fp, &cmd);
            if (error.status) goto error;

            error = execute_cmd(&cmd, data);
            if (error.status) goto error;
            break;
        case '#':
            #ifdef DEBUG_
            printf("\nDEBUG: parse_comment()\n");
            #endif
            error = parse_comment(fp);
            if (error.status) goto error;
            break;
        /* Skip whitespaces */
        case ' ':
        case '\t':
        case '\n':
            break;
        /**/
        case EOF:
            if (ferror(fp))
            {
                error.status = YN_ERR_READ;
                error.msgarg = strerror(errno);
            }
            goto error; /* End */
        default:
            #ifdef DEBUG_
            printf("\nDEBUG: ungetc()\n");
            #endif
            if (ungetc(c, fp) == EOF)
            {
                error.status = YN_ERR_UNGETC;
                error.msgarg = strerror(errno);
                goto error;
            }
            #ifdef DEBUG_
            printf("\nDEBUG: parse_note()\n");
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
    int idx = 0;

    static char notename[YN_NOTEBUF_SIZE];
    static char octavebuf[YN_NOTEBUF_SIZE];
    static char durbuf[YN_NOTEBUF_SIZE];

    memset(notebuf, 0, sizeof(notebuf));

    error = yn_readword(fp, YN_NOTEBUF_SIZE, notebuf);
    if (error.status)
        goto error;

    #ifdef DEBUG_
    printf("DEBUG: notebuf: \"%s\"\n", notebuf);
    #endif

    error = get_notename(notebuf, &idx, notename);
    if (error.status)
        goto error;

    #ifdef DEBUG_
    printf("DEBUG: notename: \"%s\"\n", notename);
    #endif

    error = write_noteid(notename, &note.id);
    if (error.status)
        goto error;

    #ifdef DEBUG_
    printf("DEBUG: noteid: %d\n", note.id);
    #endif

    error = get_octave(notebuf, &idx, octavebuf);
    if (error.status)
        goto error;

    #ifdef DEBUG_
    printf("DEBUG: octavebuf: \"%s\"\n", octavebuf);
    #endif

    error = write_octave(octavebuf, &note.octave);
    if (error.status)
        goto error;

    #ifdef DEBUG_
    printf("DEBUG: octave: %d\n", note.octave);
    #endif

    error = get_duration(notebuf, &idx, durbuf);
    if (error.status)
    {
        printf("DEBUG: error: %d\n", error.status);
        goto error;
    }

   #ifdef DEBUG_
    printf("DEBUG: durbuf: \"%s\"\n", durbuf);
    #endif

    error = write_duration(durbuf, &note.duration);
    if (error.status)
        goto error;

    #ifdef DEBUG_
    printf("DEBUG: duration: %d\n", note.duration);
    #endif

    error = append_note(note, data);

    error:
    return error;
}

YnoteErr get_notename(const char *word, int *index, char *notename)
{
    YnoteErr error = {0};

    int c, i;

    for (i = *index; word[i]; i++)
    {
        c = tolower(word[i]);
        if (!yn_is_alpha(c))
            break;

        notename[i - *index] = c;
    }

    notename[i - *index] = '\0';
    *index = i;
    return error;
}

YnoteErr write_noteid(const char *notename, enum YnoteNoteID *id)
{
    YnoteErr error = {0};

    if (yn_match("r", notename)
     || yn_match("x", notename))
    {
        *id = YN_NOTE_X;
    }
    else if (yn_match("c", notename)
          || yn_match("bis", notename)
          || yn_match("deses", notename))
    {
        *id = YN_NOTE_C;
    }
    else if (yn_match("cis", notename)
          || yn_match("des", notename))
    {
        *id = YN_NOTE_CIS;
    }
    else if (yn_match("d", notename)
          || yn_match("cisis", notename)
          || yn_match("eses", notename)
          || yn_match("eeses", notename))
    {
        *id = YN_NOTE_D;
    }
    else if (yn_match("dis", notename)
          || yn_match("es", notename)
          || yn_match("ees", notename))
    {
        *id = YN_NOTE_DIS;
    }
    else if (yn_match("e", notename)
          || yn_match("disis", notename)
          || yn_match("fes", notename))
    {
        *id = YN_NOTE_E;
    }
    else if (yn_match("f", notename)
          || yn_match("eis", notename)
          || yn_match("geses", notename))
    {
        *id = YN_NOTE_F;
    }
    else if (yn_match("fis", notename)
          || yn_match("ges", notename))
    {
        *id = YN_NOTE_FIS;
    }
    else if (yn_match("g", notename)
          || yn_match("fisis", notename)
          || yn_match("ases", notename)
          || yn_match("asas", notename)
          || yn_match("aeses", notename))
    {
        *id = YN_NOTE_G;
    }
    else if (yn_match("gis", notename)
          || yn_match("as", notename)
          || yn_match("aes", notename))
    {
        *id = YN_NOTE_GIS;
    }
    else if (yn_match("a", notename)
          || yn_match("gisis", notename)
          || yn_match("beses", notename))
    {
        *id = YN_NOTE_A;
    }
    else if (yn_match("ais", notename)
          || yn_match("bes", notename))
    {
        *id = YN_NOTE_AIS;
    }
    else if (yn_match("b", notename)
          || yn_match("aisis", notename)
          || yn_match("ces", notename))
    {
        *id = YN_NOTE_B;
    }
    else
    {
        error.status = YN_ERR_UNKNOWN_NOTE;
        error.msgarg = (char*) notename;
    }

    return error;
}

YnoteErr get_octave(const char *word, int *index, char *octavebuf)
{
    YnoteErr error = {0};

    int c, i;

    for (i = *index; word[i]; i++)
    {
        c = word[i];
        if (!(c == ',' || c == '\''))
            break;

        octavebuf[i - *index] = c;
    }

    octavebuf[i - *index] = '\0';
    *index = i;
    return error;
}

YnoteErr write_octave(const char *octavebuf, enum YnoteOctave *octave)
{
    YnoteErr error = {0};

    int i;
    int n_quote = 0;
    int n_comma = 0;
    int result;

    for (i = 0; octavebuf[i]; i++)
    {
        if (octavebuf[i] == '\'')
            n_quote++;
        else if (octavebuf[i] == ',')
            n_comma++;
        else
            abort();
    }

    result = n_quote - n_comma;
    if (yn_is_valid_octave(result))
        *octave = result;
    else
    {
        error.status = YN_ERR_INVALID_OCTAVE;
        error.msgarg = (char*) octavebuf;
    }

    return error;
}

YnoteErr get_duration(const char *word, int *index, char *durbuf)
{
    YnoteErr error = {0};

    int c, i;

    for (i = *index; word[i]; i++)
    {
        c = word[i];
        if (!(yn_is_number(c)))
            break;
        durbuf[i - *index] = c;
    }

    for (; word[i]; i++)
    {
        c = word[i];
        if (c != '.')
            break;
        durbuf[i - *index] = c;
    }

    durbuf[i - *index] = '\0';
    *index = i;
    return error;
}

YnoteErr write_duration(const char *durbuf_, enum YnoteDuration *duration)
{
    YnoteErr error = {0};
    static enum YnoteDuration default_dur = YN_DEFAULT_DURATION;

    size_t len = strlen(durbuf_);
    char *durbuf = malloc(++len);
    memcpy(durbuf, durbuf_, len);

    int i;
    int has_dot = 0;
    int divisor;
    int toadd;

    for (i = 0; durbuf[i]; i++)
    {
        if (durbuf[i] == '.')
        {
            has_dot = 1;
            break;
        }
    }

    durbuf[i] = '\0';
    error = yn_strtou(durbuf, 16, &divisor);
    if (has_dot) durbuf[i] = '.';
    if (error.status) {
        divisor = YN_DURATION_1 / default_dur;
        error.status = 0;
    }

    #ifdef DEBUG_
    printf("DEBUG: divisor: %d\n", divisor);
    #endif

    if (YN_DUR_1 % divisor != 0)
    {
        *duration = 0;
        error.status = YN_ERR_INVALID_DURATION;
        goto error;
    }

    *duration = YN_DUR_1 / divisor;
    #ifdef DEBUG_
    printf("DEBUG: duration: %d / %d = %d\n", YN_DUR_1, divisor, *duration);
    #endif
    toadd = *duration / 2;

    for (; durbuf[i] == '.'; i++)
    {
        *duration += toadd;
        toadd = (toadd % 2) ? 0 : (toadd / 2);
    }

    default_dur = *duration;

    #ifdef DEBUG_
    printf("DEBUG: duration: %d\n", *duration);
    #endif
error:
    free(durbuf);
    return error;
}

YnoteErr append_note(const YnoteNote note, YnoteDat *data)
{
    YnoteErr error = {0};

    if (data->notes.size >= data->notes.capacity)
    {
        if (!data->notes.capacity) data->notes.capacity = 1;
        data->notes.data = realloc(data->notes.data, sizeof(YnoteNote) * data->notes.capacity * 2);
        if (!data->notes.data)
        {
            error.status = YN_ERR_MALLOC;
            return error;
        }
    }

    memcpy(data->notes.data + data->notes.size, &note, sizeof(note));
    data->notes.size++;

    return error;
}

YnoteErr parse_cmdline(FILE *fp, YnoteCmd *cmd)
{
    YnoteErr error = {0};
    /* static to return as msgarg */
    static char line[STRBUF_SIZE];
    size_t bufi;
    static char cmdstr[STRBUF_SIZE];
    static char argbuf[STRBUF_SIZE];

    size_t i; /* arg index */

    memset(line, 0, STRBUF_SIZE);
    memset(cmdstr, 0, STRBUF_SIZE);
    memset(argbuf, 0, STRBUF_SIZE);

    error = yn_getline(fp, STRBUF_SIZE, line);
    if (error.status)
        return error;
    bufi = 0;

    #ifdef DEBUG_
    printf("DEBUG: parse_cmdline(): line = [%s]\n", line);
    printf("DEBUG: parse_cmdline(): line length = %lu\n", (unsigned long)strlen(line));
    #endif

    error = yn_readnextword_buf(line, &bufi, cmdstr, STRBUF_SIZE);

    #ifdef DEBUG_
    printf("DEBUG: parse_cmdline(): cmdstr = [%s]\n", cmdstr);
    printf("DEBUG: parse_cmdline(): strlen = %lu\n", (unsigned long)strlen(cmdstr));
    #endif

    if (error.status)
    {
        if (error.status == YN_ERR_NO_MORE_WORD)
        {
            cmd->id = YN_CMD_NULL;
            error.status = YN_ERR_OK;
        }
        else
            error.msgarg = line;
        return error;
    }

    if (strcmp(cmdstr, "tempo") == 0)
        cmd->id = YN_CMD_TEMPO;
    else if (strcmp(cmdstr, "transpose") == 0)
        cmd->id = YN_CMD_TRANSPOSE;
    /*
    else if (strcmp(cmdstr, "transpose_whole") == 0)
        cmd->id = YN_CMD_TRANSPOSE_WHOLE;
    */
    else
    {
        cmd->id = YN_CMD_NULL;
        error.status = YN_ERR_UNKNOWN_COMMAND;
        error.msgarg = cmdstr;
        return error;
    }

    for (i = 0; i < YN_CMDARG_NUMBER; i++)
    {
        error = yn_readnextword_buf(line, &bufi, argbuf, STRBUF_SIZE);
        #ifdef DEBUG_
        printf("DEBUG: argbuf: %s\n", argbuf);
        #endif
        if (error.status)
        {
            if (error.status == YN_ERR_NO_MORE_WORD)
                error.status = YN_ERR_OK;
            else
                error.msgarg = argbuf;
            break;
        }
        strncpy(cmd->arg[i], argbuf, STRBUF_SIZE);
    }

    return error;
}

YnoteErr execute_cmd(YnoteCmd *cmd, YnoteDat *data)
{
    YnoteErr error = {0};

    uint arg_u1;
    double arg_d1;

    switch (cmd->id)
    {
    case YN_CMD_TEMPO:
        error = yn_strtou(cmd->arg[0], YN_MAX_TEMPO, &arg_u1);
        if (error.status)
            break;
        data->tempo = arg_u1;
        break;
        break;
    case YN_CMD_TRANSPOSE:
        error = yn_strtou(cmd->arg[0], YN_MAX_TEMPO, &arg_u1);
        if (error.status)
            break;
        data->transpose = arg_u1;
        break;
    case YN_CMD_TRANSPOSE_WHOLE:
    /*
        error = yn_strtod(cmd->arg[0], YN_MAX_TEMPO, &arg_d1);
        if (error.status)
            break;
        data->transpose = (uint) (arg_d1 * 2);
    */
        abort();
        break;
    case YN_CMD_NULL:
    default:
        break;
    }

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
