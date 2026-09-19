#include "ynote.h"

#include <stdlib.h>
#include <string.h>
#include <errno.h>

YnoteErr yn_readword(YnoteFile file, size_t bufsize, char *buffer)
{
    YnoteErr error = {0};
    int c, i;

    char *result = malloc(bufsize);

    for (i = 0; i < bufsize; i++)
    {
        c = fgetc(file.fp);
        if (c == EOF)
        {
            if (ferror(file.fp))
            {
                error.status = YN_ERR_READ;
                error.msgarg = file.name;
                error.msgarg2 = strerror(errno);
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

    memcpy(buffer, result, bufsize);

    error:
    free(result);

    return error;
}
