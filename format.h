
#ifndef format_H
#define format_H

#include<stdint.h>


#define Elog_timestamp_size 8u
#define Elog_severity_size 1u
#define Elog_length_size 2u
#define Elog_checksum_size 1u

#define Elog_max_message_size 4096u
#define Elog_record_size 12u

#define Elog_severity_info 0u
#define Elog_severity_warning 1u
#define Elog_severity_error 2u
#define Elog_severity_critical 3u

#define CSEC_magic  "CSEC"
#define CSEC_magic_len 4u

#define CSEC_magic_max 1u
#define CSEC_magic_min 1u


#define CSEC_version_max 1u
#define CSEC_version_min 1u

#define CSEC_base_hdr_size 12u

#define off_magic 0u
#define off_version 4u
#define off_flag 5u
#define off_header_size 6u
#define off_rec_count 8u

#define flag_compressed 0x01u
#define flag_encrypted 0x02u
#define flag_cheksum 0x04u

#define known_flags_mask (flag_compressed | flag_encrypted | flag_cheksum)


#define CSEC_RECORD_HEADER_SIZE 4u

#define RECORD_TYPE_TEXT    0x01
#define RECORD_TYPE_UINT32  0x02

#define CSEC_UINT32_SIZE 4u

#endif // !format_H
