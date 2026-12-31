#include "ynote.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

YnoteErr process(int argc, char **argv);
YnoteErr process_opt(char *arg, YnoteOpt *opt);
void ynote_perror(YnoteErr error);

int main(int argc, char **argv)
{
    YnoteErr error = {0};

    error = process(argc, argv);
    ynote_perror(error);

    return error.status;
}

void ynote_help(void)
{
    printf(YN_USAGE "\n");
    exit(0);
}

void ynote_version(void)
{
    printf(YN_VERSION "\n");
    exit(0);
}

YnoteErr process(int argc, char **argv)
{
    YnoteErr error = {0};
    YnoteDat data = {{0}, YN_DEFAULT_TEMPO, 0};
    YnoteOpt opt = {0};

    int processed = 0;

    FILE *fp = NULL;
    char *filename = NULL;

    int i;

    for (i = 1; i < argc; i++)
    {
        #ifdef DEBUG_
        printf("DEBUG: Processing '%s'\n", argv[i]);
        #endif

        if (argv[i][0] == '-')
        {
            #ifdef DEBUG_
            printf("DEBUG: Processing option '%s'\n", argv[i]);
            #endif

            error = process_opt(argv[i], &opt);
            if (error.status)
                break;
        }
        else
        {
            processed++;
            filename = argv[i];

            #ifdef DEBUG_
            printf("DEBUG: Opening %s...\n", filename);
            #endif

            if (!(fp = fopen(filename, "r")))
            {
                error.status = YN_ERR_FOPEN;
                error.msgarg = strerror(errno);
                break;
            }

            #ifdef DEBUG_
            printf("DEBUG: Parsing...\n");
            #endif

            error = ynote_parse(fp, &data, opt);
            if (error.status)
                break;

            #ifdef DEBUG_
            printf("DEBUG: Parsing terminated.\n"
                   "nb of notes: %d\n"
                   "tempo: %d\n"
                   "transpose: %d\n",
                data.notes.size,
                data.tempo,
                data.transpose);
            #endif

            error = ynote_play(data, opt);
            if (error.status)
                break;
        }
    }

    error.filename = filename;

    if (!processed)
    {
        error.status = YN_ERR_BAD_USAGE;
        error.msgarg = "No file processed; Too few argument";
    }

    /* If argv[i] is an option */
    if (argv[i] != filename)
        error.filename = NULL;

    if (fp)
    {
        fclose(fp);
        fp = NULL;
    }
    free(data.notes.data);

    return error;
}

YnoteErr process_opt(char *arg, YnoteOpt *opt)
{
    YnoteErr error = {0};

    uint tempo;

    switch (arg[1])
    {
        case 'h':
            ynote_help();
            break;
        case 't':
            #ifdef DEBUG_
            printf("DEBUG: Processing -t option\n");
            #endif
            error = yn_strtou(arg+2, YN_MAX_TEMPO, &tempo);
            if (!error.status)
            {
                #ifdef DEBUG_
                printf("DEBUG: Changing default tempo to %d\n", tempo);
                #endif
                opt->tempo = tempo;
            }
            break;
        case 'v':
            #ifdef DEBUG_
            printf("DEBUG: Activating verbose mode\n");
            #endif
            opt->verbose = 1;
            break;
        case 'V':
            ynote_version();
            break;
    }

    return error;
}

/*
#define YN_PERROR(msg) do {                                                 \
        if (error.filename && error.msgarg) {                               \
            fprintf(stderr, PNAME msg "\n", error.filename, error.msgarg);  \
        } else if (error.filename) {                                        \
            fprintf(stderr, PNAME msg "\n", error.filename);                \
        } else if (error.msgarg) {                                          \
            fprintf(stderr, PNAME msg "\n", error.msgarg);                  \
        } else {                                                            \
            fprintf(stderr, PNAME msg "\n");                                \
        }                                                                   \
    } while (0)
*/

#define YN_PERROR_FM(msg) \
    fprintf(stderr, PNAME ": " msg "\n", error.filename, error.msgarg);

#define YN_PERROR_M(msg) \
    fprintf(stderr, PNAME ": " msg "\n", error.msgarg);

#define YN_PERROR_F(msg) \
    fprintf(stderr, PNAME ": " msg "\n", error.filename);

#define YN_PERROR(msg) \
    fprintf(stderr, PNAME ": " msg "\n");

void ynote_perror(YnoteErr error)
{
    switch (error.status)
    {
    case YN_ERR_OK:
        break;

    case YN_ERR_BAD_USAGE:
        YN_PERROR_M("Bad usage: '%s'");
        fprintf(stderr, YN_USAGE "\n");
        break;

    case YN_ERR_UNKNOWN_OPT:
        YN_PERROR_M("Unknown option: '%s'");
        break;

    case YN_ERR_INVALID_INT:
        YN_PERROR_M("Invalid INT: '%s'");
        break;

    case YN_ERR_TOOLONG_WORD:
        YN_PERROR_FM("%s: Too long word: %s");
        break;

    case YN_ERR_RANGE:
        YN_PERROR_M("Out of range: '%s'");
        break;

    case YN_ERR_UNKNOWN_NOTE:
        YN_PERROR_M("Unknown note: '%s'");
        break;

    case YN_ERR_INVALID_OCTAVE:
        YN_PERROR_M("Invalid octave: '%s'");
        break;

    case YN_ERR_INVALID_DURATION:
        YN_PERROR_M("Invalid duration: '%s'");
        break;

    case YN_ERR_UNKNOWN_COMMAND:
        YN_PERROR_M("Unknown command: '%s'");
        break;

    case YN_ERR_FOPEN:
        YN_PERROR_FM("%s: Failed to open file: %s");
        break;

    case YN_ERR_READ:
        YN_PERROR_FM("%s: Failed to read file: %s");
        break;

    case YN_ERR_UNGETC:
        YN_PERROR_FM("%s: Failed to ungetc to file: %s");
        break;

    case YN_ERR_MALLOC:
        YN_PERROR("Failed to malloc");
        break;

    case YN_ERR_NO_MORE_WORD:
        fprintf(stderr, PNAME ": DEBUG: Not processed flag: %d\n", error.status);
        break;

    default:
        fprintf(stderr, PNAME ": DEBUG: Unknown error code: %d\n", error.status);
        break;
    }
}
