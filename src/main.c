#include "ynote.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

YnoteErr process(int argc, char **argv);
YnoteErr process_opt(char *arg, YnoteOpt *opt);
YnoteErr process_long_opt(char *arg, YnoteOpt *opt);
void ynote_perror(YnoteErr error);

int main(int argc, char **argv)
{
    YnoteErr error = {0};

    error = process(argc, argv);
    ynote_perror(error);

    return error.status;
}

int ynote_help(void)
{
}

int ynote_version(void)
{
}

YnoteErr process(int argc, char **argv)
{
    YnoteErr error = {0};
    YnoteDat data = {NULL, YN_DEFAULT_TEMPO, 0};
    YnoteOpt opt = {0};
    YnoteFile file = {0};

    int i;

    if (argc < 2)
    {
        error.status = YN_ERR_BAD_USAGE;
        error.msgarg = "Too few argument";
        return error;
    }

    for (i = 1; i < argc; i++)
    {
        if (argv[i][0] == '-')
        {
            error = process_opt(argv[i], &opt);
            if (error.status)
                break;
        }
        else
        {
            file.name = argv[i];

            #ifdef DEBUG_
            printf("Opening %s...\n", file.name);
            #endif

            if (!(file.fp = fopen(file.name, "r")))
            {
                error.status = YN_ERR_FOPEN;
                error.msgarg = file.name;
                error.msgarg2 = strerror(errno);
                break;
            }

            #ifdef DEBUG_
            printf("Parsing...");
            #endif
            error = ynote_parse(file, &data, opt);
            if (error.status)
                break;

            error = ynote_play(data, opt);
            if (error.status)
                break;
        }
    }

    if (file.fp)
    {
        fclose(file.fp);
        file.fp = NULL;
    }
    free(data.notes);

    return error;
}

YnoteErr process_opt(char *arg, YnoteOpt *opt)
{
    YnoteErr error = {0};
    int i;

    if (arg[1] == '-')
        return process_long_opt(arg, opt);

    for (i = 0; arg[i]; i++)
    {
        switch (arg[i])
        {
        case 'h':
            ynote_help();
            break;
        case 'V':
            ynote_version();
            break;
        default:
            error.status = YN_ERR_UNKNOWN_OPT;
            arg[i+1] = '\0';
            error.msgarg = arg + i;
            break;
        }
    }

    return error;
}

YnoteErr process_long_opt(char *arg, YnoteOpt *opt)
{
}

#define YN_PERROR_PRINT(msg) do {                               \
        if (error.msgarg && error.msgarg2) {                    \
            fprintf(stderr, msg "\n", error.msgarg, error.msgarg2);  \
        } else if (error.msgarg) {                              \
            fprintf(stderr, msg "\n", error.msgarg, "");             \
        } else {                                                \
            fprintf(stderr, msg "\n", "", "");                       \
        }                                                       \
    } while (0)

void ynote_perror(YnoteErr error)
{
    switch (error.status)
    {
    case YN_ERR_OK:
        break;

    case YN_ERR_BAD_USAGE:
        YN_PERROR_PRINT(PNAME ": Bad usage: '%s'");
        fprintf(stderr, YN_USAGE "\n");
        break;

    case YN_ERR_UNKNOWN_OPT:
        YN_PERROR_PRINT(PNAME ": Unknown option: '%s'");
        break;

    case YN_ERR_TOOLONG_WORD:
        YN_PERROR_PRINT(PNAME ": Too long word: '%s'");
        break;

    case YN_ERR_FOPEN:
        YN_PERROR_PRINT(PNAME ": Failed to open file '%s': %s");
        break;

    case YN_ERR_READ:
        YN_PERROR_PRINT(PNAME ": Failed to read file '%s': %s");
        break;

    default:
        fprintf(stderr, PNAME ": DEBUG: Unknown error code: %d", error.status);
        break;
    }
}
