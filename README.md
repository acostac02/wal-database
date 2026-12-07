## Introduction

A key-value database written in C++, with durability provided by a
write-ahead log (WAL).

The WAL is an append-only file where every operation (put, remove) is
recorded *before* it is applied to the in-memory data. If the process
crashes, the database is rebuilt at startup from the last snapshot plus
the operations recorded in the WAL.

## Long-term Goal
Build a high-performance and reliable database server capable of supporting 
heavy concurrent workloads while maintaining data consistency and low latency. 
Planned features include a client-server architecture with user authentication 
and authorization, as well as support for storing and managing data formats beyond
plain text key-value pairs, including JSON, XML, and other structured document 
types.

## Current Features

- Multi-user key-value database with user creation, authentication and account deletion
- In-memory store with put, get and remove operations scoped by user ownership
- Dedicated persistent user database with durable user metadata storage
- Storage Engine abstraction that orchestrates user management, key-value operations, WAL replay, checkpointing and crash recovery
- Binary snapshot files for both key-value data and user data
- Binary WAL with per-record CRC-32 validation and automatic replay on startup
- Durable WAL appends: each record is fsynced before put, remove, createUser or deleteUser returns
- Atomic snapshots: snapshots are written to temporary files, fsynced and atomically replaced
- Automatic checkpointing: when the WAL reaches a configurable size threshold, all persistent state is snapshotted and the WAL is reset
- WAL segmentation with automatic segment rotation
- Persistent WAL writer: the active WAL segment remains open between appends and is fsynced after each record
- Crash recovery through snapshot restoration and WAL replay
- Thread-safe access using shared and exclusive locking primitives
- TCP server to handle the client requests (single threaded for now)

## Roadmap
- Bit-flip corruption test
- Key-value server with HTTP API
- Authentication and per-user access control
- Possibility to add more data-type saving (json, images...)
- Maybe make lock key-level instead of database-level

## On-disk format

All integers are little-endian (fixed width). Strings are
[length: uint32][bytes], without terminator.

### Snapshot (`dbfile.db`)

magic "KVDB" | version u32 (2) | checkpoint_lsn u64 | count u64 | pairs...

pair: owner_id u64 | key (string) | value (string)

The snapshot is written to `dbfile.db.tmp`, fsynced and atomically
renamed over `dbfile.db`.

### WAL (`walfiles/wal_NNNNNN.log`)

The WAL is split into segments named `wal_000000.log`, `wal_000001.log`, ...
(zero-padded id, never reused). A new segment is created when the active
one would exceed the maximum segment size.

Segment header (16 bytes):
magic "KVWL" | version u32 (2) | first_lsn u64

Followed by records:
record: len u32 | crc32 u32 | payload

payload (len bytes, covered by the CRC-32):
lsn u64 | owner_id u64 | op u8 | key (string) | value (string, PUT only)

op: 0x01 = PUT, 0x02 = REMOVE (no value)

## Communication protocol (TCP)

Binary request/response protocol over TCP. 
The client sends a request and waits for the corresponding response; the connection remains open, and each connection has its own session.

All multi-byte integers are transmitted using the machine's native byte order (no network byte order conversion is performed, therefore little-endian in practice).

### Base types used

| Type     | Codifica                                                      |
|----------|---------------------------------------------------------------|
| `uint8`  | 1 byte                                                        |
| `uint32` | 4 byte                                                        |
| `string` | `uint32` length + N byte of data (without terminator `\0`)    |

### Richiesta (client → server)

| Field         | Dimension            | Description                         |
|---------------|---------------------:|-------------------------------------|
| `command`     | 1 byte               | Command code                        |
| `payloadSize` | 4 byte               | Payload length (bytes)              |
| `payload`     | `payloadSize` byte   | Arguments, coded as `string`        |

### Comands

| Codice | Comando      | Auth | Payload                                        | Payload response (if `success=1`) |
|-------:|--------------|:----:|------------------------------------------------|-----------------------------------|
| 1      | `CreateUser` | no   | `string` username , `string` password hash     | user Id (see notes)               |
| 2      | `Login`      | no   | `string` credenziale 1, `string` password hash | `"Login successful"`              |
| 3      | `Put`        | sì   | `string` key, `string` value                   | empty                             |
| 4      | `Get`        | sì   | `string` key                                   | key associated value              |
| 5      | `Has`        | sì   | `string` key                                   | `"true"`                          |
| 6      | `Remove`     | sì   | `string` key                                   | `"Removed"`                       |
| 7      | `DeleteUser` | sì   | none (`payloadSize = 0`)                       | `"Success"`                       |

An unknown code get as response the `"Unknown command"` error.
Code 8 (invalid) closes the connection without a response.

### Risposta (server → client)

| Field         | Dimension            | Description                                 |
|---------------|---------------------:|---------------------------------------------|
| `success`     | 1 byte               | `1` = success, `0` = error                  |
| `payloadSize` | 4 byte               | Length (byte) of the next field             |
| `payload`     | `payloadSize` byte   | A `string` (`uint32` + data)       |

Note: The response payload is itself a string, and therefore contains a second length prefix. The value of payloadSize is always 4 + text_length. 
For an empty payload, payloadSize = 4, and the 4 bytes are 00 00 00 00.

If an error occurs (success = 0), the payload contains a textual error message

### Messaggi di errore

| Messagge                 | When?                                            |
|--------------------------|--------------------------------------------------|
| `Authentication failed`  | `Login` with wrong credentials                   |
| `Not authenticated`      | protect command before the `Login`               |
| `Key not found`          | `Get`, `Has`, `Remove` on a not existent key     |
| `Unknown command`        | unknown command code                             |
| (exception text)         | internal error during the computation            |

 `Has` on a non-existent key returns success = 0 and "Key not found"; there is no distinct "false" response separate from an error.

### Session

Authentication state is maintained per connection: Login associates a user with the socket, and subsequent commands do not carry credentials.

CreateUser does not automatically log the user in.

DeleteUser terminates the session (authenticated = false).

After an inactivity timeout (MAX_IDLE, 6 minutes), the connection is closed..

## NOTES
- When a new user is created, the response send the id as a string and not as a uint64_t type.
- Max payload size is set to 16MB.
- Max idle for the client disconnection is set to 6 minutes.