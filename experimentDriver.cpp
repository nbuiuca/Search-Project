// Group project
// team member 3

#include <iostream>
#include <fstream>
#include <string>
#include <chrono>

#include "BST.h"   
#include "AVL.h"  
#include "HashTable.h" 
#include "LinearSearch.h"
// include 5th

const std::string data_file_10k = "random_values_10k.txt";
const std::string data_file_1m = "random_values_1m.txt";
const std::string data_file_10m = "random_values_10m.txt";

// Function to load data
template <typename ADT>
void load_data(ADT& adt, const std::string& filename)
{
    std::ifstream infile(filename);
    int value;
    while (infile >> value)
    {
        adt.insert(value);
    }
}

// to perform time things using chrono
template <typename ADT>
void test_insert(ADT& adt, const std::string& filename)
{
    std::ifstream infile(filename);
    int value;
    auto start = std::chrono::high_resolution_clock::now();
    int inserted = 0, not_inserted = 0;
    while (infile >> value)
    {
        // Check if the value already exists before inserting
        if (!adt.search(value)) // Check if the value is already in the ADT
        {
            adt.insert(value);
            inserted++;
        }
        else
        {
            not_inserted++;
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    std::cout << "Insert operation took " << duration.count() << " seconds.\n";
    std::cout << "Successfully inserted: " << inserted << "\n";
    std::cout << "Not inserted (duplicates): " << not_inserted << "\n";
}

// Function to perform search operation and report timing
template <typename ADT>
void test_search(ADT& adt, const std::string& filename)
{
    std::ifstream infile(filename);
    int value;
    auto start = std::chrono::high_resolution_clock::now();
    int found = 0, not_found = 0;
    while (infile >> value)
    {
        // Directly perform the search without exceptions
        if (adt.search(value))
        {
            found++;
        }
        else
        {
            not_found++;
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    std::cout << "Search operation took " << duration.count() << " seconds.\n";
    std::cout << "Successfully found: " << found << "\n";
    std::cout << "Not found: " << not_found << "\n";
}

// Function to perform delete operation and report timing
template <typename ADT>
void test_delete(ADT& adt, const std::string& filename)
{
    std::ifstream infile(filename);
    int value;
    auto start = std::chrono::high_resolution_clock::now();
    int deleted = 0, not_deleted = 0;
    while (infile >> value)
    {
        // Check if the value exists before trying to delete
        if (adt.search(value)) // Check if the value exists before trying to delete
        {
            adt.remove(value);
            deleted++;
        }
        else
        {
            not_deleted++;
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> duration = end - start;

    std::cout << "Delete operation took " << duration.count() << " seconds.\n";
    std::cout << "Successfully deleted: " << deleted << "\n";
    std::cout << "Not deleted (value not found): " << not_deleted << "\n";
}

int main()
{
    // Instantiate each ADT
    BST<int> bst;
    AVL avl;
    HashTable hashtable;
    LinearSearch linearsearch;
    // put the 5th one here

    // Load data into the ADTs for the 10k dataset
    std::cout << "Loading data into BST, AVL, HashTable, and LinearSearch...\n";
    load_data(bst, data_file_10k);
    load_data(avl, data_file_10k);
    load_data(hashtable, data_file_10k);
    load_data(linearsearch, data_file_10k);
    // put 5th one here

    // Test insert operation for each ADT for 10k dataset
    std::cout << "Testing insert operation for each ADT...\n";
    test_insert(bst, data_file_10k);
    test_insert(avl, data_file_10k);
    test_insert(hashtable, data_file_10k);
    test_insert(linearsearch, data_file_10k);
    // 5th one here

    // Test search operation for each ADT for 10k dataset
    std::cout << "Testing search operation for each ADT...\n";
    test_search(bst, data_file_10k);
    test_search(avl, data_file_10k);
    test_search(hashtable, data_file_10k);
    test_search(linearsearch, data_file_10k);
    // put 5th one here

    // Test delete operation for each ADT for 10k dataset
    std::cout << "Testing delete operation for each ADT...\n";
    test_delete(bst, data_file_10k);
    test_delete(avl, data_file_10k);
    test_delete(hashtable, data_file_10k);
    test_delete(linearsearch, data_file_10k);
    // put 5th one here

    // Repeat for 1 million and 10 million items if needed
    std::cout << "Testing for 1 million and 10 million data sets...\n";
    load_data(bst, data_file_1m);
    load_data(avl, data_file_1m);
    load_data(hashtable, data_file_1m);
    load_data(linearsearch, data_file_1m);
    // put 5th one here

    test_insert(bst, data_file_1m);
    test_insert(avl, data_file_1m);
    test_insert(hashtable, data_file_1m);
    test_insert(linearsearch, data_file_1m);
    // put 5th one here

    test_search(bst, data_file_1m);
    test_search(avl, data_file_1m);
    test_search(hashtable, data_file_1m);
    test_search(linearsearch, data_file_1m);
    // put 5th one here

    test_delete(bst, data_file_1m);
    test_delete(avl, data_file_1m);
    test_delete(hashtable, data_file_1m);
    test_delete(linearsearch, data_file_1m);
    // put 5th one here

    // Repeat for 10 million items
    load_data(bst, data_file_10m);
    load_data(avl, data_file_10m);
    load_data(hashtable, data_file_10m);
    load_data(linearsearch, data_file_10m);
    // put 5th one here

    test_insert(bst, data_file_10m);
    test_insert(avl, data_file_10m);
    test_insert(hashtable, data_file_10m);
    test_insert(linearsearch, data_file_10m);
    // put 5th one here

    test_search(bst, data_file_10m);
    test_search(avl, data_file_10m);
    test_search(hashtable, data_file_10m);
    test_search(linearsearch, data_file_10m);
    // put 5th one here

    test_delete(bst, data_file_10m);
    test_delete(avl, data_file_10m);
    test_delete(hashtable, data_file_10m);
    test_delete(linearsearch, data_file_10m);
    // put 5th one here

    return 0;
}

