#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>
#include "blockchain.h"

int main(void) {
    static struct blockchain bc;
    unsigned char first[DATA_SIZE] = "first";
    unsigned char second[DATA_SIZE] = "second";

    /* Require each hash to start with two zero bytes. */
    unsigned char difficulty[SHA256_DIGEST_LENGTH];
    memset(difficulty, 0xff, sizeof difficulty);
    difficulty[0] = 0;
    difficulty[1] = 0;

    bc_init(&bc, difficulty);
    bc_add_block(&bc, first);
    bc_add_block(&bc, second);

    int ok = bc_verify(&bc) == 0;
    printf("Chain is %s\n", ok ? "valid" : "invalid");
    return ok ? 0 : 1;
}
