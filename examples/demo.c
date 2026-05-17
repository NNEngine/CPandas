#include "../includes/libs.h"
#include "../includes/main.h"
#include "../includes/column_create.h"


int main(){
	struct Column *column_int8 = column_ones("ones", 15, INT8);

	column_print(column_int8);

	printf("%s ", column_int8->column_name);
	printf("%d ", column_int8->size);
	printf("%d ", column_int8->capacity);
	printf("%d ", column_int8->item_size);
	printf("%d \n", column_int8->dtype);


	struct Column *column_int16 = column_ones("ones", 15, INT16);

	column_print(column_int16);

	printf("%s ", column_int16->column_name);
	printf("%d ", column_int16->size);
	printf("%d ", column_int16->capacity);
	printf("%d ", column_int16->item_size);
	printf("%d \n", column_int16->dtype);

	column_free(column_int8);
	column_free(column_int16);

	float x = 187.879;
	struct Column *column_s = column_scalar("scaler column", 10, FLOAT, &x);
	column_print(column_s);
	column_free(column_s);


	return 0;
}
