#include "ynote.h"

#include <stdlib.h>
#include <string.h>
#include <errno.h>

YnoteErr yn_readword(FILE *fp, size_t bufsize, char *buffer)
{
    YnoteErr error = {0};
    int c, i;

    char *result = malloc(bufsize);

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
            break;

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

YnoteErr yn_strtou(char *number, uint max, uint *dest)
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

    ok:
    *dest = result;
    return error;
}
