#ifndef ELOG_H

#define ELOG_H

#include<stdio.h>
#include<stdint.h>
#include"types.h"

int get_file_size(FILE* f, uint_fast64_t* size);

ElogStatus inspect_log(FILE* f);
const char* elog_status_name(ElogStatus status);

#endif // !ELOG_H
