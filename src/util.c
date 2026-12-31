#include "ynote.h"

#include <stdlib.h>
#include <string.h>
#include <errno.h>

YnoteErr yn_readword(FILE *fp, size_t bufsize, char *buffer)
{
    YnoteErr error = {0};
    int c, i;

    char *result = malloc(bufsize);
    if (!result)
    {
        error.status = YN_ERR_MALLOC;
        goto error;
    }

    for (i = 0; i < bufsize-1; i++)
    {
        c = fgetc(fp);
        if (c == EOF)
        {
            if (ferror(fp))
            {
                error.status = YN_ERR_READ;
                error.msgarg = strerror(errno);
                goto error;
            }
            break;
        }

        if (yn_is_whitespace(c))
        {
            ungetc(c, fp);
            break;
        }

        result[i] = c;
    }

    if (i >= bufsize)
    {
        error.status = YN_ERR_TOOLONG_WORD;
        error.msgarg = buffer;
    }

    result[i+1] = '\0';
    memcpy(buffer, result, bufsize);

    error:
    free(result);

    return error;
}

YnoteErr yn_readnextword_buf(const char *sbuf, size_t *idx, char *buffer, size_t bufsize)
{
    YnoteErr error = {0};
    int c, i, bufi;

    char *result = malloc(bufsize);
    if (!result)
    {
        error.status = YN_ERR_MALLOC;
        goto error;
    }

    for (bufi = *idx; sbuf[bufi]; bufi++)
    {
        if (!yn_is_whitespace(sbuf[bufi]))
            break;
    }

    for (i = 0; i < bufsize-1 && sbuf[bufi+i]; i++)
    {
        c = sbuf[bufi+i];

        if (yn_is_whitespace(c) || !c)
            break;

        result[i] = c;
    }

    if (i == 0)
    {
        error.status = YN_ERR_NO_MORE_WORD;
        goto error;
    }

    if (i >= bufsize - 1)
    {
        error.status = YN_ERR_TOOLONG_WORD;
        error.msgarg = buffer;
    }

    result[i] = '\0';
    memcpy(buffer, result, i + 1);

    *idx = bufi + i;

    error:
    free(result);

    return error;
}


YnoteErr yn_strtou(const char *number, uint max, uint *dest)
{
    YnoteErr error = {0};

    uint result;
    char *end;

    result = (uint) strtol(number, &end, 10);
    if (errno == ERANGE)
    {
        error.status = YN_ERR_RANGE;
        goto error;
    }
    else if (end == number || *end != '\0')
    {
        error.status = YN_ERR_INVALID_INT;
        goto error;
    }

    if (max < result || result < 0)
    {
        error.status = YN_ERR_RANGE;
        goto error;
    }

    goto ok;

    error:
    error.msgarg = number;
    return error;

    ok:
    *dest = result;
    return error;
}

YnoteErr yn_getline(FILE *fp, size_t bufsize, char *buffer)
{
    YnoteErr error = {0};
    int i, c;

    char *result = malloc(bufsize);
    if (!result)
    {
        error.status = YN_ERR_MALLOC;
        goto error;
    }

    for (i = 0; i < bufsize; i++)
    {
        c = fgetc(fp);
        if (c == EOF)
        {
            if (ferror(fp))
            {
                error.status = YN_ERR_READ;
                error.msgarg = strerror(errno);
                goto error;
            }
            break;
        }
        else if (c == '\n')
            break;

        result[i] = c;
    }

    result[i] = '\0';
    memcpy(buffer, result, bufsize);

    goto ok;

    error:
    free(result);

    ok:
    return error;
}

