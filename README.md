# Simple Blockchain in C

A lightweight, from-scratch implementation of a blockchain and proof-of-work mining engine written in C. The project demonstrates cryptographic block chaining, SHA-256 hashing via OpenSSL, nonce-based proof-of-work mining, and full chain integrity verification.

## Features

- **SHA-256 Block Hashing**: Uses OpenSSL's `libcrypto` to hash each block's core data.
- **Proof-of-Work (Mining)**: Iterates over a 32-bit nonce until the resulting block hash is less than or equal to a configured difficulty target.
- **Chain Linking**: Each block stores the hash of the previous block (`p_hash`), starting with a zeroed hash for the genesis block.
- **Integrity Verification**: Validates:
  - Recalculated block hashes against stored hashes
  - Previous-hash linkage between consecutive blocks
  - Compliance with the configured difficulty target
- **Memory Safe**: Clean memory management with no leaks or undefined behavior.

## Project Structure

```text
.
├── CMakeLists.txt
├── README.md
├── include/
│   └── blockchain.h      # Core data structures and public API
└── src/
    └── blockchain.c      # Blockchain initialization, mining, and verification

Core Data Structures

Each block consists of a block_core (the data that is hashed) and the resulting hash:

- index: Sequential block number starting at 0.
- timestamp: Creation time using clock_gettime(CLOCK_REALTIME, ...).
- data: Fixed-size payload (DATA_SIZE bytes).
- p_hash: SHA-256 digest of the previous block (zeroed for the first block).
- nonce: 32-bit integer adjusted during mining to satisfy the difficulty target.
- hash: SHA-256 digest of the current block_core.

Build

Requirements:
- C compiler (clang or gcc)
- CMake 3.10+
- OpenSSL (libcrypto)

Compile:
mkdir build
cd build
cmake ..
make

Usage

The library exposes three core functions:

int bc_init(struct blockchain *bc, unsigned char difficulty[SHA256_DIGEST_LENGTH]);
int bc_add_block(struct blockchain *bc, const unsigned char data[DATA_SIZE]);
int bc_verify(struct blockchain *bc);

Initialization:
bc_init() clears the blockchain state and optionally sets a 32-byte difficulty target. If difficulty is NULL (or all zeros), no proof-of-work constraint is applied.

Adding and Mining Blocks:
bc_add_block() constructs a new block core, copies the previous block's hash, and increments nonce from 0 until the computed SHA-256 hash satisfies the difficulty condition.

Verification:
bc_verify() walks the chain and returns 0 if every block's hash, previous-hash link, and difficulty target is valid; otherwise it returns -1.

How It Works:
1. Block creation: index, timestamp, data, and p_hash are populated.
2. Mining: The block core is hashed repeatedly with increasing nonce values.
3. Difficulty comparison: The 32-byte SHA-256 digest is compared byte-by-byte against the target digest.
4. Verification: Recomputing every block's hash confirms that no data, nonce, or previous hash has been altered.
