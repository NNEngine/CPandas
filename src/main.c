#include "libs.h"
#include "main.h"
#include "column_create.h"



/* ---------------------------------------- */
/* dtype -> size mapping */
/* ---------------------------------------- */

static size_t dtype_size(enum DTYPE dtype)
{
    switch(dtype) {

        case INT8:	return sizeof(int8_t);
        case INT16:	return sizeof(int16_t);
        case INT32:	return sizeof(int32_t);
        case INT64:	return sizeof(int64_t);
        case UINT8:	return sizeof(uint8_t);
        case UINT16:	return sizeof(uint16_t);
        case UINT32:	return sizeof(uint32_t);
        case UINT64:	return sizeof(uint64_t);
        case FLOAT:	return sizeof(float);
        case DOUBLE:	return sizeof(double);
        case LONG_DOUBLE:	return sizeof(long double);
        default:	return 0;
    }
}

/* ---------------------------------------- */
/* safe string duplication */
/* ---------------------------------------- */

static char *string_duplicate(const char *str)
{
    if(!str)
        return NULL;

    size_t len = strlen(str);

    char *copy = malloc(len + 1);

    if(!copy)
        return NULL;

    memcpy(copy, str, len + 1);

    return copy;
}

/* ---------------------------------------- */
/* column allocation */
/* ---------------------------------------- */

struct Column *column_allocation(const char *column_name, size_t size, enum DTYPE dtype){
    size_t elem_size = dtype_size(dtype);

    if(elem_size == 0) {
        fprintf(stderr,
                "column_allocation: unsupported dtype\n");

        return NULL;
    }

    struct Column *new_column = malloc(sizeof *new_column);

    if(!new_column) {
        fprintf(stderr,
                "column_allocation: failed "
                "to allocate Column struct (%s)\n",
                strerror(errno));

        return NULL;
    }

    /* ------------------------------------ */
    /* duplicate column name */
    /* ------------------------------------ */

    new_column->column_name = string_duplicate(column_name);

    if(!new_column->column_name) {
        fprintf(stderr,
                "column_allocation: failed "
                "to duplicate column name (%s)\n",
                strerror(errno));

        free(new_column);

        return NULL;
    }

    /* ------------------------------------ */
    /* integer overflow protection */
    /* ------------------------------------ */

    if(size > SIZE_MAX / elem_size) {
        fprintf(stderr,
                "column_allocation: "
                "size overflow detected\n");

        free(new_column->column_name);
        free(new_column);

        return NULL;
    }

    /* ------------------------------------ */
    /* allocate contiguous memory */
    /* ------------------------------------ */

    new_column->array = calloc(size, elem_size);

    if(!new_column->array) {
        fprintf(stderr,
                "column_allocation: failed "
                "to allocate array (%s)\n",
                strerror(errno));

        free(new_column->column_name);
        free(new_column);

        return NULL;
    }

    /* ------------------------------------ */
    /* metadata */
    /* ------------------------------------ */

    new_column->size      = size;
    new_column->capacity  = size;
    new_column->item_size = elem_size;
    new_column->dtype     = dtype;

    return new_column;
}

/* ---------------------------------------- */
/* free column */
/* ---------------------------------------- */

void column_free(struct Column *column){
    if(!column) return;

    free(column->column_name);

    free(column->array);

    free(column);
}


static void print_border(size_t width)
{
    printf("+");

    for(size_t i = 0; i < width + 2; i++)
        printf("-");

    printf("+\n");
}

#define BUFFER_SIZE 128


void column_print(struct Column *column)
{
    if(!column) return;

    char buffer[BUFFER_SIZE];

    size_t max_width = strlen(column->column_name);

    /* ---------------------------------- */
    /* find maximum width */
    /* ---------------------------------- */

    for(size_t i = 0; i < column->size; i++){

        switch(column->dtype){

            case INT8:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRId8,
                         ((int8_t*)column->array)[i]);
                break;

            case INT16:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRId16,
                         ((int16_t*)column->array)[i]);
                break;

            case INT32:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRId32,
                         ((int32_t*)column->array)[i]);
                break;

            case INT64:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRId64,
                         ((int64_t*)column->array)[i]);
                break;

            case UINT8:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRIu8,
                         ((uint8_t*)column->array)[i]);
                break;

            case UINT16:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRIu16,
                         ((uint16_t*)column->array)[i]);
                break;

            case UINT32:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRIu32,
                         ((uint32_t*)column->array)[i]);
                break;

            case UINT64:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRIu64,
                         ((uint64_t*)column->array)[i]);
                break;

            case FLOAT:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%.3f",
                         ((float*)column->array)[i]);
                break;

            case DOUBLE:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%.3lf",
                         ((double*)column->array)[i]);
                break;

            case LONG_DOUBLE:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%.3Lf",
                         ((long double*)column->array)[i]);
                break;

            default:
                return;
        }

        size_t len = strlen(buffer);

        if(len > max_width)
            max_width = len;
    }

    /* ---------------------------------- */
    /* top border */
    /* ---------------------------------- */

    print_border(max_width);

    /* ---------------------------------- */
    /* column name */
    /* ---------------------------------- */

    printf("| %-*s |\n",
           (int)max_width,
           column->column_name);

    print_border(max_width);

    /* ---------------------------------- */
    /* rows */
    /* ---------------------------------- */

    for(size_t i = 0; i < column->size; i++){

        switch(column->dtype){

            case INT8:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRId8,
                         ((int8_t*)column->array)[i]);
                break;

            case INT16:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRId16,
                         ((int16_t*)column->array)[i]);
                break;

            case INT32:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRId32,
                         ((int32_t*)column->array)[i]);
                break;

            case INT64:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRId64,
                         ((int64_t*)column->array)[i]);
                break;

            case UINT8:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRIu8,
                         ((uint8_t*)column->array)[i]);
                break;

            case UINT16:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRIu16,
                         ((uint16_t*)column->array)[i]);
                break;

            case UINT32:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRIu32,
                         ((uint32_t*)column->array)[i]);
                break;

            case UINT64:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%" PRIu64,
                         ((uint64_t*)column->array)[i]);
                break;

            case FLOAT:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%.3f",
                         ((float*)column->array)[i]);
                break;

            case DOUBLE:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%.3lf",
                         ((double*)column->array)[i]);
                break;

            case LONG_DOUBLE:
                snprintf(buffer,
                         BUFFER_SIZE,
                         "%.3Lf",
                         ((long double*)column->array)[i]);
                break;

            default:
                return;
        }

        printf("| %-*s |\n",
               (int)max_width,
               buffer);
    }

    /* ---------------------------------- */
    /* bottom border */
    /* ---------------------------------- */

    print_border(max_width);
}
