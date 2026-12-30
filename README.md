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
