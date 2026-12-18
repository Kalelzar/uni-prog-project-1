#pragma once
#include <cstdint>
static const size_t BLOCK_SIZE = 64;

struct Block {
    uint64_t values[BLOCK_SIZE];
    size_t len;
    Block* next;
};

void freeBlock(Block* block);
Block* newBlock();
bool append(Block* block, uint64_t value);
size_t blockLen(Block* block);