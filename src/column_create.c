#include "libs.h"
#include "main.h"
#include "column_create.h"


struct Column *column_ones(const char *column_name, size_t size, enum DTYPE dtype){
	struct Column *new_column = column_allocation(column_name, size, dtype);

	if(!new_column) return NULL;

	switch(new_column->dtype){
		case INT8:
			for(size_t i = 0; i < size; i++){
				((int8_t*)new_column->array)[i] = 1;
			}
			break;

		case INT16:
			for(size_t i = 0; i < size; i++){
				((int16_t*)new_column->array)[i] = 1;
			}
			break;

		case INT32:
			for(size_t i = 0; i < size; i++){
				((int32_t*)new_column->array)[i] = 1;
			}
			break;
		case INT64:
			for(size_t i = 0; i < size; i++){
				((int64_t*)new_column->array)[i] = 1;
			}
			break;

		case UINT8:
			for(size_t i = 0; i < size; i++){
				((uint8_t*)new_column->array)[i] = 1;
			}
			break;
		case UINT16:
			for(size_t i = 0; i < size; i++){
				((uint16_t*)new_column->array)[i] = 1;
			}
			break;
		case UINT32:
			for(size_t i = 0; i < size; i++){
				((uint32_t*)new_column->array)[i] = 1;
			}
			break;
		case UINT64:
			for(size_t i = 0; i < size; i++){
				((uint64_t*)new_column->array)[i] = 1;
			}
			break;

		case FLOAT:
			for(size_t i = 0; i < size; i++){
				((float *)new_column->array)[i] = 1.0f;
			}
			break;
		case DOUBLE:
			for(size_t i = 0; i < size; i++){
				((double *)new_column->array)[i] = 1.0;
			}
			break;
		case LONG_DOUBLE:
			for(size_t i = 0; i < size; i++){
				((long double *)new_column->array)[i] = 1.0L;
			}
			break;

		default: return NULL;
	}

	return new_column;
}


struct Column *column_zeros(const char *column_name, size_t size, enum DTYPE dtype){
	struct Column *new_column = column_allocation(column_name, size, dtype);

	if(!new_column) return NULL;

	switch(new_column->dtype){
		case INT8:
			for(size_t i = 0; i < size; i++){
				((int8_t*)new_column->array)[i] = 0;
			}
			break;

		case INT16:
			for(size_t i = 0; i < size; i++){
				((int16_t*)new_column->array)[i] = 0;
			}
			break;

		case INT32:
			for(size_t i = 0; i < size; i++){
				((int32_t*)new_column->array)[i] = 0;
			}
			break;
		case INT64:
			for(size_t i = 0; i < size; i++){
				((int64_t*)new_column->array)[i] = 0;
			}
			break;

		case UINT8:
			for(size_t i = 0; i < size; i++){
				((uint8_t*)new_column->array)[i] = 0;
			}
			break;
		case UINT16:
			for(size_t i = 0; i < size; i++){
				((uint16_t*)new_column->array)[i] = 0;
			}
			break;
		case UINT32:
			for(size_t i = 0; i < size; i++){
				((uint32_t*)new_column->array)[i] = 0;
			}
			break;
		case UINT64:
			for(size_t i = 0; i < size; i++){
				((uint64_t*)new_column->array)[i] = 0;
			}
			break;

		case FLOAT:
			for(size_t i = 0; i < size; i++){
				((float *)new_column->array)[i] = 0.0f;
			}
			break;
		case DOUBLE:
			for(size_t i = 0; i < size; i++){
				((double *)new_column->array)[i] = 0.0;
			}
			break;
		case LONG_DOUBLE:
			for(size_t i = 0; i < size; i++){
				((long double *)new_column->array)[i] = 0.0L;
			}
			break;

		default: return NULL;
	}

	return new_column;
}

struct Column *column_scalar(const char *column_name, size_t size, enum DTYPE dtype, void *num){
	struct Column *new_column = column_allocation(column_name, size, dtype);

	if(!new_column) return NULL;

	switch(new_column->dtype){
		case INT8:
			for(size_t i = 0; i < size; i++){
				((int8_t*)new_column->array)[i] = *((int8_t *)num);
			}
			break;

		case INT16:
			for(size_t i = 0; i < size; i++){
				((int16_t*)new_column->array)[i] = *((int16_t *)num);
			}
			break;

		case INT32:
			for(size_t i = 0; i < size; i++){
				((int32_t*)new_column->array)[i] = *((int32_t *)num);
			}
			break;
		case INT64:
			for(size_t i = 0; i < size; i++){
				((int64_t*)new_column->array)[i] = *((int64_t *)num);
			}
			break;

		case UINT8:
			for(size_t i = 0; i < size; i++){
				((uint8_t*)new_column->array)[i] = *((uint8_t *)num);
			}
			break;
		case UINT16:
			for(size_t i = 0; i < size; i++){
				((uint16_t*)new_column->array)[i] = *((uint16_t *)num);
			}
			break;
		case UINT32:
			for(size_t i = 0; i < size; i++){
				((uint32_t*)new_column->array)[i] = *((uint32_t *)num);
			}
			break;
		case UINT64:
			for(size_t i = 0; i < size; i++){
				((uint64_t*)new_column->array)[i] = *((uint64_t *)num);
			}
			break;

		case FLOAT:
			for(size_t i = 0; i < size; i++){
				((float *)new_column->array)[i] = *((float *)num);
			}
			break;
		case DOUBLE:
			for(size_t i = 0; i < size; i++){
				((double *)new_column->array)[i] = *((double *)num);
			}
			break;
		case LONG_DOUBLE:
			for(size_t i = 0; i < size; i++){
				((long double *)new_column->array)[i] = *((long double *)num);
			}
			break;

		default: return NULL;
	}

	return new_column;
}
