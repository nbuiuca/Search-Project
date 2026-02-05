#pragma once
// linearsearch.h
#ifndef LINEAR_SEARCH_H
#define LINEAR_SEARCH_H

#include <list>
#include <algorithm>

class LinearSearch {
private:
    std::list<int> data;

public:
    void insert(int val) {
        data.push_back(val);
    }

    bool search(int val) const {
        return std::find(data.begin(), data.end(), val) != data.end();
    }

    bool remove(int val) {
        auto it = std::find(data.begin(), data.end(), val);
        if (it != data.end()) {
            data.erase(it);
            return true;
        }
        return false;
    }
};

#endif
