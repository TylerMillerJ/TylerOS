#pragma once

#include <stddef.h>

#include "datastructures/hashmap/hashmap.h"


//linear probing hashmap: hashes the key by the size of the capacity of the hashmap and inserts at the array index if nothing is in that slot, otherwise checks the next index

//resize at 70% capacity

namespace DataStructures {

//insert Key, Value pair in map, linear probing
        bool insert(const Key& key, const Value& value);

        //searches inside of map for key, returns value if found, (void* if not found)
        Value* find(const Key& key);
    
        //delete value in map
        bool delete(const Key& key);

        //checks if map is at capacity
        bool isAtCapacity() const;

        //resize map when reaching capacity
        void resize();

        //states of slots to track deletions
        enum class BucketState{ Empty, Full, Deleted};

    
        size_t hash(const Key& key) const;


}