/* columm_create.h */

#ifndef COLUMN_CREATE_H
#define COLUMN_CREATE_H


struct Column *column_ones(const char *column_name, size_t size, enum DTYPE dtype);
struct Column *column_zeros(const char *column_name, size_t size, enum DTYPE dtype);
struct Column *column_scalar(const char *column_name, size_t size, enum DTYPE dtype, void *num);


#endif
