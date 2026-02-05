#pragma once
// hashtable.h
#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <vector>
#include <list>

class HashTable {
private:
    std::vector<std::list<int>> table;
    int size;

    int hashFunction(int key) const {
        return key % size;
    }

public:
    HashTable(int sz = 100003) : size(sz), table(sz) {}

    void insert(int key) {
        int index = hashFunction(key);
        table[index].push_back(key);
    }

    bool search(int key) const {
        int index = hashFunction(key);
        for (int val : table[index])
            if (val == key) return true;
        return false;
    }

    bool remove(int key) {
        int index = hashFunction(key);
        auto& chain = table[index];
        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (*it == key) {
                chain.erase(it);
                return true;
            }
        }
        return false;
    }
};

#endif