
#include <stddef.h>

#include "memory/AllocHashMap/AllocHashMap.h"


//linear probing hashmap: hashes the key by the size of the capacity of the hashmap and inserts at the array index if nothing is in that slot, otherwise checks the next index


    //insert Key, Value pair in map, linear probing, will overwrite if duplicate
    bool AllocHashMap::insert(word_t key, word_t value)
    {        
        if (isFull()){
            return false;
        }

        size_t keyLocation = hash(key);

        while (Map[keyLocation].state == BucketState::Full && Map[keyLocation].key != key) {
            ++keyLocation;
            keyLocation %= Capacity;
        }

        //if the key is new, count it
        if (Map[keyLocation].state != BucketState::Full){
            ++count;
        }

        Map[keyLocation].key = key;
        Map[keyLocation].value = value;
        Map[keyLocation].state = BucketState::Full;


        return true;
    }

    //searches inside of map for key, returns value if found, (nullptr if not found)
    word_t* AllocHashMap::find(word_t key){


        size_t keyLocation = hash(key);

        size_t steps = 0;

        while(Map[keyLocation].state == BucketState::Full || Map[keyLocation].state == BucketState::Removed){
            if (Map[keyLocation].state == BucketState::Full && Map[keyLocation].key == key) {
                return &Map[keyLocation].value;
            }
            //next possible slot
            keyLocation = (keyLocation + 1) % Capacity;
            if (++steps >= Capacity){
                break;
            }
            }

        return nullptr;
    }

    //marks value in map as Removed if present
    bool AllocHashMap::remove(word_t key){

        size_t keyLocation = hash(key);

        size_t steps = 0;
        
        while(Map[keyLocation].state == BucketState::Full || Map[keyLocation].state == BucketState::Removed){
            if (Map[keyLocation].state == BucketState::Full && Map[keyLocation].key == key) {
                Map[keyLocation].state = BucketState::Removed;
                --count;
                return true;
            } 
            keyLocation = (keyLocation + 1) % Capacity;        
            if (++steps >= Capacity){
                break;
            }
        }
    
        return false;

    }

    //true if the map is full (beyond a hashmaps load)
    bool AllocHashMap::isFull() const {
        return count * 10 >= Capacity * 7;
    }

size_t AllocHashMap::hash(word_t key) const{
    //Hash written by Claude.ai under my guidance
        key >>= 3;                 // drop the 3 low bits, which are always 0
        key *= 2654435761u;        // Knuth multiplicative hash: spreads bits across the whole number
        return key % Capacity;
    }

