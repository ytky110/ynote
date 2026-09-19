#include "ynote.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

YnoteErr parse_note(YnoteFile file, YnoteDat *data);
YnoteErr get_notename(const char *word, size_t bufsize, char *notename);

YnoteErr parse_cmdline(YnoteFile file, YnoteCmd *cmd);
YnoteErr execute_cmd(YnoteCmd cmd, YnoteDat *data);
YnoteErr parse_comment(YnoteFile file);

YnoteErr ynote_parse(YnoteFile file, YnoteDat *data, YnoteOpt opt)
{
    YnoteErr error = {0};
    YnoteCmd cmd;

    int c;

    while (1)
    {
        #ifdef DEBUG_
        printf("fgetc()\n");
        #endif
        c = fgetc(file.fp);

        switch (c)
        {
        case '!':
            #ifdef DEBUG_
            printf("parse_cmdline()\n");
            #endif
            error = parse_cmdline(file, &cmd);
            if (error.status) goto error;
            error = execute_cmd(cmd, data);
            if (error.status) goto error;
            break;
        case '#':
            #ifdef DEBUG_
            printf("parse_comment()\n");
            #endif
            error = parse_comment(file);
            if (error.status) goto error;
            break;
        /* Skip whitespaces */
        case ' ':
        case '\t':
        case '\n':
            break;
        case EOF:
            if (ferror(file.fp))
            {
                error.status = YN_ERR_READ;
                error.msgarg = file.name;
                error.msgarg2 = strerror(errno);
            }
            goto error; /* End */
        default:
            #ifdef DEBUG_
            printf("ungetc()\n");
            #endif
            if (ungetc(c, file.fp) == EOF)
            {
                error.status = YN_ERR_UNGETC;
                error.msgarg = file.name;
                error.msgarg2 = strerror(errno);
                goto error;
            }
            #ifdef DEBUG_
            printf("parse_note()\n");
            #endif
            error = parse_note(file, data);
            if (error.status) goto error;
            break;
        }
    }

    error:
    return error;
}

YnoteErr parse_note(YnoteFile file, YnoteDat *data)
{
    YnoteErr error;
    YnoteDat result = *data;
    /* static to return when error */
    static char notebuf[YN_NOTEBUF_SIZE];

    char notename[YN_NOTEBUF_SIZE];

    memset(notebuf, 0, sizeof(notebuf));

    error = yn_readword(file, YN_NOTEBUF_SIZE, notebuf);
    if (error.status)
        goto error;

    error = get_notename(notebuf, YN_NOTEBUF_SIZE, notename);

    #ifdef DEBUG_
    printf("notename: %s\n", notename);
    abort();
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

YnoteErr parse_cmdline(YnoteFile file, YnoteCmd *cmd)
{
}

YnoteErr execute_cmd(YnoteCmd cmd, YnoteDat *data)
{
}

YnoteErr parse_comment(YnoteFile file)
{
}
