# Part 2 Binary File Formats

Every file starts with the same 12 byte header: magic (4 characters), version (int32), record count (int32).
All numbers are stored little endian exactly as the C++ structs are laid out in memory.

## users.bin

Magic `USER`, version 1. Fixed size records of 128 bytes. Record n starts at byte 12 + n * 128.

| Field | Type | Offset | Size |
|-------|------|--------|------|
| user_id | int32 | 0 | 4 |
| username | char[32] | 4 | 32 |
| salt | char[17] | 36 | 17 |
| password_hash | char[65] | 53 | 65 |
| (padding) | | 118 | 2 |
| role | int32 (0 investigator, 1 admin) | 120 | 4 |
| active | uint8 | 124 | 1 |
| (padding) | | 125 | 3 |

## history.bin

Magic `HIST`, version 1. Append only log, fixed size records of 128 bytes. Old records are never changed.

| Field | Type | Offset | Size |
|-------|------|--------|------|
| entry_id | int32 | 0 | 4 |
| (padding) | | 4 | 4 |
| timestamp | int64 (unix seconds) | 8 | 8 |
| user_id | int32 | 16 | 4 |
| action_type | int32 | 20 | 4 |
| record_type | int32 | 24 | 4 |
| record_id | int32 | 28 | 4 |
| summary | char[96] | 32 | 96 |

## config.bin

Magic `CONF`, version 1, count 1. One record of 36 bytes: nine int32 values in this order.

| Index | Setting | Default | Allowed |
|-------|---------|---------|---------|
| 0 | max_actions (X) | 20 | 1 to 100000 |
| 1 | window_minutes (Y) | 60 | 1 to 10080 |
| 2 | max_cases | 100 | 1 to 100000 |
| 3 | max_suspects | 50 | 1 to 100000 |
| 4 | max_evidence | 100 | 1 to 100000 |
| 5 | max_active | 15 | 1 to 100000 |
| 6 | priority_threshold | 7 | 1 to 10 |
| 7 | poll_seconds | 2 | 1 to 60 |
| 8 | locked | 0 | 0 or 1 |

## archive.bin

Magic `ARCH`, version 1. Records have different lengths, so the server rebuilds an offset table in memory
when it starts. Each record is a 32 byte header, then the symbol table, then the Huffman coded data.

| Part | Type | Size |
|------|------|------|
| archive_id | int32 | 4 |
| symbol_count | int32 | 4 |
| original_size (bytes of text) | int32 | 4 |
| data_bytes | int32 | 4 |
| timestamp | int64 | 8 |
| created_by (user id) | int32 | 4 |
| (padding) | int32 | 4 |
| symbol table: symbol_count entries of (symbol int32, count int32) | | 8 each |
| coded bits, first bit in the highest bit of each byte, last byte padded with zeros | | data_bytes |

## Part 1 files

`cases.bin`, `suspects.bin`, `evidence.bin`, `relationships.bin` and `index.bin` are written by the Part 1 storage code.
The server reads and writes `cases.bin` and `index.bin` through that code without changing it.