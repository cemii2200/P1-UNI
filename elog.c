#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>
#include "event.h"
#include "format.h"
#include "types.h"




int get_file_size(FILE* f, uint_fast64_t* size)
{
	if (_fseeki64(f, 0, SEEK_END) != 0)
		return 0;

	__int64 result = _ftelli64(f);

	if (result < 0)
		return 0;

	*size = (uint_fast64_t)result;

	if (_fseeki64(f, 0, SEEK_SET) != 0)
		return 0;

	return 1;
}

const char* elog_status_name(ElogStatus status) {
	switch (status) {
	case Elog_ok:
		return "Elog_ok";
	case Elog_ERR_OPEN:
		return "Elog_ERR_OPEN";
	case Elog_ERR_read:
		return "Elog_ERR_read";
	case Elog_ERR_turncate:
		return "Elog_ERR_turncate";
	case Elog_ERR_BAD_timestamp:
		return "Elog_ERR_BAD_timestamp";
	case Elog_ERR_BAD_severity:
		return "Elog_ERR_BAD_severity";
	case Elog_ERR_BAD_length:
		return "Elog_ERR_BAD_length";
	case Elog_ERR_BAD_cheksum:
		return "Elog_ERR_BAD_cheksum";
	default:
		return "Unknown status";
	}
}

uint64_t remaining_bytes(uint64_t file_size, uint64_t offset) {
	if (offset > file_size) {
		return 0;
	}

	return file_size - offset;

}
	

ElogStatus inspect_log(FILE* f)
{
	uint64_t file_size = 0;
	uint64_t offset = 0;
	unsigned int record_count = 0;

	if (!get_file_size(f, &file_size)) {		printf("Error: Unable to determine file size.\n");

		return Elog_ERR_read;
	}

	while (offset < file_size)
	{
		record_count++;

		if(file_size - offset < 11)
		{
			printf("Error: Truncated log file at record %u, offset %llu.\n",
				record_count,
				(unsigned long long)offset);			
			return Elog_ERR_turncate;
		}
		ElogRecord hdr;
		uint8_t raw_header[ELOG_RECORD_HEADER_SIZE];
		uint8_t* message = NULL;

		ElogStatus status =
			read_record_header(f, &hdr, raw_header);

		if (status == Elog_ok) {

			uint64_t required =
				(uint64_t)hdr.message_length + 1ULL;

			if (required > remaining_bytes(file_size, offset + 11ULL)) {
				status = Elog_ERR_turncate;
			}
		}

		if (status == Elog_ok) {
			status = read_record_data(
				f,
				&hdr,
				raw_header,
				&message
			);
		
		}
		if (status != Elog_ok)
		{
			printf("DEBUG status = %d\n", (int)status);

			printf(
				"Error: Failed to read record %u at offset %llu.\n",
				record_count,
				(unsigned long long)offset
			);

			printf("Error: %s\n", elog_status_name(status));

			free(message);
			return status;
		
		}

		offset += 11ULL + hdr.message_length + 1ULL;
		printf("#%u @0x%llX severity=%u length=%u\n",
			record_count,
			(unsigned long long)(offset - 12ULL - hdr.message_length),
			hdr.severity,
			hdr.message_length
		);
	}
	return Elog_ok;
}