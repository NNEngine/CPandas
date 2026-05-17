/* main.h */

#ifndef MAIN_H
#define MAIN_H

#include "libs.h"

enum DTYPE{
	/* int */
	INT8,
	INT16,
	INT32,
	INT64,

	/* uint */
	UINT8,
	UINT16,
	UINT32,
	UINT64,

	FLOAT,
	DOUBLE,
	LONG_DOUBLE,
};


struct Column {
    char *column_name;

    size_t size;
    size_t capacity;

    size_t item_size;

    enum DTYPE dtype;

    void *array;
};

static size_t dtype_size(enum DTYPE dtype);

struct Column *column_allocation(const char *column_name, size_t size, enum DTYPE dtype);
void column_free(struct Column *column);

static void print_border(size_t width);
void column_print(struct Column *column);



#endif
