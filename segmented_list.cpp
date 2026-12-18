#include "segmented_list.hpp"

#include <cstdint>
#include <cstdlib>
#include <cstring>

void freeBlock(Block* block){
    if(block == nullptr) return;
    freeBlock(block->next);
    free(block);
}

Block* newBlock() {
    Block* block = (Block*) malloc(sizeof(Block));
    if(block == nullptr) return nullptr;
    memset(block, 0, sizeof(Block));
    return block;
}

bool append(Block* block, uint64_t value){
    while(block->len == BLOCK_SIZE){
        if(block->next == nullptr) {
            block->next = newBlock();
            if(block->next == nullptr) {
                return false;
            }
        }
        block = block->next;
    }

    block->values[block->len++] = value;

    return true;
}

size_t blockLen(Block* block){
    size_t len = block->len;
    while(block->next != nullptr){
        block = block->next;
        len += block->len;
    }

    return len;
}