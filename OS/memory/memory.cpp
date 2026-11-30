// OS/memory/memory.cpp
#include "memory.h"
#include "boot/multiboot.h"
#include "math/math.h"
#include "panic/panic.h"
#include "datastructures/hashmap/hashmap.h"

extern "C" char kernel_end[];          // set by the linker script

struct BlockOfMemory {
    word_t start;
    word_t end;
};

struct AvailableMemory {
    word_t blockCounts; //initalized to 1
    BlockOfMemory blocks[127];
};

static AvailableMemory availableMemory;
static word_t heapStart = 0;
static word_t heapEnd = 0;

//For mapping starting addresses to the size of the current allocations
static DataStructures::Map mallocSizes;

void Memory::init(uint32_t bootloaderMagic, word_t multibootInfoAddr) {
    if (bootloaderMagic != MULTIBOOT_MAGIC) {
        panic("Not started by a Multiboot bootloader");
    }

    auto* info = (MultibootInfo*)multibootInfoAddr;
    if ((info->flags & MULTIBOOT_FLAG_MMAP) == 0) {
        panic("Bootloader did not provide a memory map");
    }

    word_t kernelEnd = (word_t)kernel_end;

    // Find the usable region the kernel ends in; the heap is the rest of it
    word_t current = info->mmapAddr;
    word_t mapEnd  = info->mmapAddr + info->mmapLength;

    while (current < mapEnd) {
        auto* entry = (MemoryMapEntry*)current;
        uint64_t regionStart = entry->addr;
        uint64_t regionEnd   = entry->addr + entry->len;

        if (entry->type == MEMORY_USABLE &&
            regionStart <= kernelEnd && kernelEnd < regionEnd) {
            heapStart = Math::alignUp(kernelEnd, (word_t)4096);

            uint64_t maxAddress = (uint64_t)Math::maxOf<word_t>();
            heapEnd = (word_t)(regionEnd > maxAddress ? maxAddress : regionEnd);
        }

        current += entry->size + 4;    // +4 because "size" doesn't count itself
    }

    if (heapStart == 0 || heapStart >= heapEnd) {
        panic("No usable memory after the kernel");
    }

    // The heap starts as one big free block
        BlockOfMemory intialMemory = {.start = heapStart, .end = heapEnd};
        availableMemory.blockCounts = 1;
        availableMemory.blocks[0] = intialMemory;


}

word_t Memory::peek(word_t address) {
    return *(volatile word_t*)address;
}

void Memory::poke(word_t address, word_t value) {
    *(volatile word_t*)address = value;
}

//find available heap memory of parameter size and returns pointer to begining adress, saves the size allocated in a allocation map
void* Memory::alloc(word_t size) {
    // TODO: walk freeList, find a block big enough, split it, return its address

    //design 2
    //limitation: Does not make use of small chunks to form a big chunk, if running out of large spaces
            //could use a link from end to next start in a struct, and save together all the range of addresses
            //paging will be implmeented later to put together fragmented parts into larger chunks of memory
    
    size = Math::alignUp(size, (word_t)8);

    for (word_t i = 0; i < availableMemory.blockCounts; i++){
        word_t availableMemorykSize = availableMemory.blocks[i].end - availableMemory.blocks[i].start;
        if (size <= availableMemorykSize){
        
        word_t MemoryStart = availableMemory.blocks[i].start;

            if (size == availableMemorykSize){
                --availableMemory.blockCounts;
                //delete this block from the array
            }
            else {
            availableMemory.blocks[i].start += size;
        }

        mallocSizes.insert(MemoryStart, size);
        return (void *)MemoryStart;
    }
}
    //nullptr = no free memory left
    return nullptr;


}


//frees heap memory; knows the size allocated from the allocation map 
void Memory::deAlloc(void *startAddress) {

    //search map for size of this memory allocation
    //delete entry from map

    //rejoin the memory to the heap
    //ensure to join memeory segments if overlapping
    //otherwise add a new segment and count++
}