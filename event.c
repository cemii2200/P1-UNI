#include"event.h"
#include"format.h"
#include<stdlib.h>

ElogStatus read_exact(FILE* f, uint8_t* buf, size_t size)
{
	size_t count = fread(buf, 1, size, f);

	if (count == size)
		return Elog_ok;

	if (ferror(f))
		return Elog_ERR_read;

	return Elog_ERR_turncate;
}

uint16_t decode_u16_le(const uint8_t * data)
	{
		return (uint16_t)data[0] | ((uint16_t)data[1] << 8);
	}

uint64_t decode_u64_le(const uint8_t* data)
{
	return (uint64_t)data[0] | ((uint64_t)data[1] << 8) | ((uint64_t)data[2] << 16) | ((uint64_t)data[3] << 24) |
		((uint64_t)data[4] << 32) | ((uint64_t)data[5] << 40) | ((uint64_t)data[6] << 48) | ((uint64_t)data[7] << 56);
}

ElogStatus validate_header(const ElogRecord* hdr)
{
	if (hdr->severity > Elog_severity_critical)
		return Elog_ERR_BAD_severity;

	if (hdr->message_length > Elog_max_message_size)
		return Elog_ERR_BAD_length;

	return Elog_ok;
}

ElogStatus read_record_header(
    FILE* f,
    ElogRecord* hdr,
    uint8_t raw_header[ELOG_RECORD_HEADER_SIZE])
{
    ElogStatus status = read_exact(
        f,
        raw_header,
        ELOG_RECORD_HEADER_SIZE
    );

    if (status != Elog_ok)
        return status;

    hdr->timestamp = decode_u64_le(raw_header);
    hdr->severity = raw_header[8];
    hdr->message_length = decode_u16_le(raw_header + 9);

    return validate_header(hdr);
}

uint8_t calculate_checksum_update(
	uint8_t checksum,
	const uint8_t* data,
	size_t length)
{
	for (size_t i = 0; i < length; i++)
		checksum ^= data[i];

	return checksum;
}

ElogStatus read_record_data(
    FILE* f,
    const ElogRecord* record_hdr,
    const uint8_t raw_header[ELOG_RECORD_HEADER_SIZE],
    uint8_t** message)
{
    *message = NULL;

    uint16_t length = record_hdr->message_length;

    if (length > Elog_max_message_size)
        return Elog_ERR_BAD_length;

    uint8_t* buf = malloc(length ? length : 1);

    if (buf == NULL)
        return Elog_ERR_read;

    ElogStatus status = read_exact(f, buf, length);

    if (status != Elog_ok) {
        free(buf);
        return status;
    }

    uint8_t stored_checksum;

    status = read_exact(f, &stored_checksum, 1);

    if (status != Elog_ok) {
        free(buf);
        return status;
    }

    uint8_t calculated_checksum = 0;

    calculated_checksum = calculate_checksum_update(
        calculated_checksum,
        raw_header,
        ELOG_RECORD_HEADER_SIZE
    );

    calculated_checksum = calculate_checksum_update(
        calculated_checksum,
        buf,
        length
    );

    if (calculated_checksum != stored_checksum) {
        free(buf);
        return Elog_ERR_BAD_cheksum;
    }

    *message = buf;

    return Elog_ok;
}