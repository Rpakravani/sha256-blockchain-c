#include "blockchain.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int bc_init(struct blockchain *bc, unsigned char difficulty[SHA256_DIGEST_LENGTH]) {
  if (bc == NULL)
    return -1;

  memset(bc, 0, sizeof(struct blockchain));

  if (difficulty != NULL) {
    memcpy(bc->difficulty, difficulty, SHA256_DIGEST_LENGTH);
  }

  return 0;
}
void compute_hash(struct block *b) {
  SHA256((unsigned char *)&b->core, sizeof(struct block_core), b->hash);
}
int bc_add_block(struct blockchain *bc, const unsigned char data[DATA_SIZE]) {
  if (bc == NULL || bc->count >= BLOCKCHAIN_SIZE)
    return -1;
  struct block *new_block = &bc->blocks[bc->count];
  new_block->core.index = bc->count;

  new_block->core.timestamp.tv_sec = time(NULL);
  new_block->core.timestamp.tv_nsec = 0;

  memcpy(new_block->core.data, data, DATA_SIZE);

  if (bc->count == 0) {
    memset(new_block->core.p_hash, 0, SHA256_DIGEST_LENGTH);
  } else {
    memcpy(new_block->core.p_hash, bc->blocks[bc->count - 1].hash, SHA256_DIGEST_LENGTH);
  }

  new_block->core.nonce = 0;

  int has_difficulty = 0;
  for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
    if (bc->difficulty[i] != 0) {
      has_difficulty = 1;
      break;
    }
  }

  while (1) {
    compute_hash(new_block);
    if (!has_difficulty) {
      break;
    }
    int valid = 1;
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
      if (new_block->hash[i] < bc->difficulty[i]) {
        break;
      } else if (new_block->hash[i] > bc->difficulty[i]) {
        valid = 0;
        break;
      }
    }
    if (valid) {
      break;
    }
    new_block->core.nonce++;
  }
  bc->count++;
  return 0;
}

int bc_verify(struct blockchain *bc) {
  if (bc == NULL)
    return -1;
  for (size_t i = 0; i < bc->count; i++) {
    struct block *b = &bc->blocks[i];

    unsigned char recalculated_hash[SHA256_DIGEST_LENGTH];
    SHA256((unsigned char *)&b->core, sizeof(struct block_core), recalculated_hash);

    if (memcmp(recalculated_hash, b->hash, SHA256_DIGEST_LENGTH) != 0) {
      printf("Verification failed: Hash mismatch at block %zu\n", i);
      return -1;
    }

    if (i == 0) {
      unsigned char zeros[SHA256_DIGEST_LENGTH] = {0};
      if (memcmp(b->core.p_hash, zeros, SHA256_DIGEST_LENGTH) != 0) {
        printf("Verification failed: First block p_hash is not zero\n");
        return -1;
      }
    } else {
      if (memcmp(b->core.p_hash, bc->blocks[i - 1].hash, SHA256_DIGEST_LENGTH) != 0) {
        printf("Verification failed: Chain broken at block %zu\n", i);
        return -1;
      }
    }

    int has_difficulty = 0;
    for (int j = 0; j < SHA256_DIGEST_LENGTH; j++) {
      if (bc->difficulty[j] != 0) {
        has_difficulty = 1;
        break;
      }
    }
    if (has_difficulty) {
      int valid = 1;
      for (int j = 0; j < SHA256_DIGEST_LENGTH; j++) {
        if (b->hash[j] < bc->difficulty[j]) {
          break;
        } else if (b->hash[j] > bc->difficulty[j]) {
          valid = 0;
          break;
        }
      }
      if (!valid) {
        printf("Verification failed: Block %zu does not meet difficulty\n", i);
        return -1;
      }
    }
  }
  return 0;
}
