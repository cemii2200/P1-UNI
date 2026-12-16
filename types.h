#ifndef types_H
#define types_H

#include<stdint.h>
#include"format.h"

typedef enum {
	CSEC_ok = 0,
	CSEC_ERR_OPEN,
	CSEC_ERR_close,
	CSEC_ERR_GET_SIZE,
	CSEC_ERR_SHORT,
	CSEC_ERR_READ,
	CSEC_ERR_BAD_MAGIC,
	CSEC_ERR_BAD_VER,
	CSEC_ERR_BAD_HDR_SIZE,
}Csecstatus;

typedef struct {
	uint8_t magic[CSEC_magic_len];
	uint8_t version;
	uint8_t flags;
	uint16_t header_size;
	uint32_t record_count;
}CsecsHeader;


typedef struct {

	uint8_t type;
	uint8_t flags;
	uint16_t length;

}Csecrecordhdr;

typedef enum {
	CSEC_MODE_STRICT = 0,
	CSEC_MODE_LENIENT ,
}CsecParseMode;

typedef enum {
	Elog_ok = 0,
	Elog_ERR_OPEN,
	Elog_ERR_read,
	Elog_ERR_turncate,
	Elog_ERR_BAD_timestamp,
	Elog_ERR_BAD_severity,
	Elog_ERR_BAD_length,
	Elog_ERR_BAD_cheksum,
}ElogStatus;

typedef enum {
	Elog_info = Elog_severity_info,
	Elog_warning = Elog_severity_warning,
	Elog_error = Elog_severity_error,
	Elog_critical = Elog_severity_critical
}ElogSeverity;

typedef struct {
	uint64_t timestamp;
	uint8_t severity;
	uint16_t message_length;
}ElogRecord;

#endif // !types_H
