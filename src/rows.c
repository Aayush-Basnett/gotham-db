#include "rows.h"
#include <stdint.h>
#include <string.h>


void serialize_row(Row* source, void* destination){
    /*
    Converts a row structure into a flat sequence of bytes for storage/transmission
    Params: source - pointer to the row to serialize
            destination - pointer to memory location where serialized data should be stored
    */
   memcpy((char*)destination + ID_OFFSET, &(source->id), ID_SIZE);
   memcpy((char*)destination + USERNAME_OFFSET, &(source->username), USERNAME_SIZE);
   memcpy((char*)destination + EMAIL_OFFSET, &(source->email), EMAIL_SIZE);
}
void deserialize_row(void* source, Row* destination){
    /*
    Converts a flat sequence of bytes back into a row structure
    Params: source - pointer to the serialized data
            destination - pointer to the row structure where deserialized data should be stored
    */
   memcpy(&(destination->id), (char*)source + ID_OFFSET, ID_SIZE);
   memcpy(&(destination->username),(char*) source + USERNAME_OFFSET, USERNAME_SIZE);
   memcpy(&(destination->email), (char *)source + EMAIL_OFFSET, EMAIL_SIZE);
}
