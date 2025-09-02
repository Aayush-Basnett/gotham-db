#ifndef ROWS_H
#define ROWS_H
#include <stdint.h>
#include "types.h"


#define size_of_attribute(Struct, Attribute) sizeof(((Struct*)0)->Attribute) //macro to get size of attribute in a struct
//Its just asking the compiler to give us the size of the attribute(field inside a struct) in bytes
#define ID_SIZE sizeof(((Row*)0)->id)
#define USERNAME_SIZE sizeof(((Row*)0)->username)
#define EMAIL_SIZE sizeof(((Row*)0)->email)

#define ID_OFFSET 0
#define USERNAME_OFFSET (ID_OFFSET + ID_SIZE)
#define EMAIL_OFFSET (USERNAME_OFFSET + USERNAME_SIZE)
#define ROW_SIZE (ID_SIZE + USERNAME_SIZE + EMAIL_SIZE)

#endif // GOTHAM_DB_PRJ_INCLUDE_ROWS_H