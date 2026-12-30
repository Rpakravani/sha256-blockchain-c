# Simple Blockchain in C

A lightweight blockchain with proof-of-work mining, written in C. Blocks are hashed with SHA-256 through OpenSSL, linked by their hashes, and checked by a full chain verifier.

## Features

- **SHA-256 block hashing** using OpenSSL's `libcrypto`
- **Proof-of-work mining** that searches a 32-bit nonce until the block hash meets a difficulty target
- **Chain linking**, with each block storing the hash of the block before it
- **Chain verification** that detects altered blocks, broken links, and hashes that miss the target

## Project Structure

```text
.
├── CMakeLists.txt
├── README.md
├── include/
│   └── blockchain.h    # Data structures and public API
└── src/
    └── blockchain.c    # Initialization, mining, and verification
```

## Build

### Requirements

- C compiler (`clang` or `gcc`)
- CMake 3.10+
- OpenSSL (`libcrypto`)

### Compile

```bash
mkdir build
cd build
cmake ..
make
```

### Run the demo

```bash
./blockchain
```

The demo mines two blocks, then verifies the chain:

```text
Chain is valid
```

## API

```c
int bc_init(struct blockchain *bc, unsigned char difficulty[SHA256_DIGEST_LENGTH]);
int bc_add_block(struct blockchain *bc, const unsigned char data[DATA_SIZE]);
int bc_verify(struct blockchain *bc);
```

| Function | Description |
| --- | --- |
| `bc_init` | Clears the blockchain and sets the 32-byte difficulty target. If `difficulty` is `NULL` or all zeros, no proof-of-work is required. |
| `bc_add_block` | Builds a new block, links it to the previous one, and mines it. |
| `bc_verify` | Checks the whole chain. Returns `0` if it is valid and `-1` if it is not. |

### Example

```c
#include <stdio.h>
#include "blockchain.h"

int main(void) {
    static struct blockchain bc;
    unsigned char data[DATA_SIZE] = "hello";

    bc_init(&bc, NULL);
    bc_add_block(&bc, data);

    printf("%s\n", bc_verify(&bc) == 0 ? "valid" : "invalid");
    return 0;
}
```

## Block Layout

Each block holds a `block_core`, which is the data that gets hashed, and the resulting `hash`.

| Field | Description |
| --- | --- |
| `index` | Block number, starting at 0 |
| `timestamp` | Creation time from `clock_gettime(CLOCK_REALTIME, ...)` |
| `data` | Fixed-size payload of `DATA_SIZE` bytes |
| `p_hash` | Hash of the previous block, or all zeros for the first block |
| `nonce` | 32-bit value adjusted during mining |
| `hash` | SHA-256 digest of the `block_core` |

## How It Works

1. **Create:** The block's index, timestamp, data, and previous hash are filled in.
2. **Mine:** The nonce starts at 0 and increases until the block's hash is less than or equal to the difficulty target, compared byte by byte.
3. **Verify:** Every block is rehashed and compared with its stored hash. Its link to the previous block and its difficulty target are checked too.
