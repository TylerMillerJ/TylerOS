
#pragma once
#include <stddef.h>
#include "architeture/architeture.h"


    class AllocHashMap {
        public:

            //insert Key, Value pair in map, linear probing
            bool insert(const word_t key, const word_t value);

            //searches inside of map for key, returns value if found, (nullptr if not found)
            word_t* find(const word_t key);
        
            //delete value in map
            bool remove(const word_t key);

            //checks if map size reaches hashmap maxload which is roughly 70% of its capacity/size
            bool isFull() const;

        private:
            //states of slots to track deletions
            enum class BucketState{ Empty, Full, Removed};
            
            // one bucket per array slot in the table holding has key, value, and state
            struct Bucket {
                word_t key;
                word_t value;
                BucketState state = BucketState::Empty;
            };

            //Current count of items inside of HashMap
            size_t count = 0;

            

            //why?
            static constexpr size_t Capacity = 1459;   // prime, ~1,000 allocations at 70%

            //Linear Probing HashMap
            Bucket Map[Capacity];

            //hash(Key)
            size_t hash(word_t key) const;
        };


