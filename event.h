#ifndef Event_h
#define Event_h

#include <stdio.h>
#include <stdint.h>
#include "types.h"

#define ELOG_RECORD_HEADER_SIZE 11u

ElogStatus read_exact(FILE* f, uint8_t* buf, size_t size);

uint16_t decode_u16_le(const uint8_t* data);
uint64_t decode_u64_le(const uint8_t* data);

ElogStatus read_record_header(
    FILE* f,
    ElogRecord* hdr,
    uint8_t raw_header[ELOG_RECORD_HEADER_SIZE]
);

ElogStatus read_record_data(
    FILE* f,
    const ElogRecord* record_hdr,
    const uint8_t raw_header[ELOG_RECORD_HEADER_SIZE],
    uint8_t** message
);

ElogStatus validate_header(const ElogRecord* header);

uint8_t calculate_checksum_update(
    uint8_t checksum,
    const uint8_t* data,
    size_t length
);

#endif