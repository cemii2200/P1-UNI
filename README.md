# P1-UNI

# ELOG File Inspector

A modular C implementation for inspecting binary `ELOG` files. The program reads log records sequentially, validates record structure and boundaries, verifies checksums, and reports metadata from the command line.

## Features

- Inspect binary `ELOG` files via a command-line interface (CLI).
- Determine total file size and track the active parsing offset across records.
- Read and decode fixed-size headers and variable-length log payloads sequentially.
- Extract record metadata, including timestamp, severity level, and message length.
- Validate severity codes, payload length bounds, and record checksums.
- Detect truncated, out-of-bounds, or malformed log records early.
- Propagate and report parsing outcomes using explicit status codes.
- Separate file-handling utilities and log-inspection logic into distinct C modules.

## CS Alignment

This exercise connects low-level C programming with core **Computer Science** coursework and systems fundamentals:

- **Systems Programming & Operating Systems:** Binary file I/O, stream positioning/offsets, buffer management, defensive boundary checking against out-of-bounds reads, and dynamic heap allocation (`malloc` / `free`) with proper lifetime and error cleanup.
- **Data Representation & Computer Architecture:** Interpreting raw byte streams in memory, distinguishing fixed-size headers from variable-length fields, byte-level indexing, and understanding alignment/endianness considerations in binary formats.
- **Software Engineering & Modularity:** Decomposition into cohesive modules (file I/O vs. domain parsing), clean internal interfaces, and explicit status-code error handling instead of silent failure.
- **Data Integrity & Reliability Engineering:** Structural invariant validation (valid severity ranges, length constraints, and checksum verification) and fault detection on corrupted or incomplete persistence files—similar to diagnostic tools used in storage, telemetry, and embedded systems.

## Usage Example

### Input

```text
E:\RT\tamrin\18-main\x64\Debug>18-main.exe inspect events.bin
```

### OutPut
```
#1 @0x0 severity=0 length=14#2 @0x1A severity=1 length=25#3 @0x3F severity=2 length=25Log file inspection completed success
```
