#include<stdio.h>
#include<stdint.h>
#include"elog.h"

int main(int argc, char* argv[]) {

	if (argc != 3 || strcmp(argv[1], "inspect") != 0) {
		fprintf(stderr, "Usage: %s inspect <elog_file>\n", argv[0]);
		return 1;
	}
	FILE* f = fopen(argv[2], "rb");

	if (f == NULL) {
		fprintf(stderr, "Error: Unable to open log file.\n");
		return 1;	
	}
	ElogStatus status = inspect_log(f);

	fclose(f);

	if (status != Elog_ok) {
		fprintf(stderr, "Error: %s\n", elog_status_name(status));
		return 1;
	}

	printf("Log file inspection completed successfully.\n");
	return 0;

}