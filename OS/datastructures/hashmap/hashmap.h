
#pragma once
#include <stddef.h>

namespace DataStructures {


    template <typename Key, typename Value, size_t Capacity>
        class HashMap {
            public:
                //insert Key, Value pair in map, linear probing
                bool insert(const Key& key, const Value& value);

                //searches inside of map for key, returns value if found, (void* if not found)
                Value* find(const Key& key);
            
                //delete value in map
                bool delete(const Key& key);

            private:
                //checks if map is at capacity 70% capacity
                bool isAtCapacity() const;

                //resize map when reaches 70% capacity 
                void resize();

                //states of slots to track deletions
                enum class BucketState{ Empty, Full, Deleted};

                struct Bucket {
                    Key key;
                    Value value;
                    BucketState state = BucketState::Empty;
                }

                //Linear Probing HashMap
                Bucket Map[Capacity];

                //Current count of items inside of HashMap
                size_t count = 0;

                //hash(Key)
                size_t hash(const Key& key) const;
            };

        }
#include "hashmap.tpp"


