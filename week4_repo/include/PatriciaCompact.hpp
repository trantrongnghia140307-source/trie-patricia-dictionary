#pragma once

#include <cstddef>
#include <string>
#include <vector>

typedef struct CompactPatriciaNode
{
    std::string label;
    std::vector<struct CompactPatriciaNode *> children;
    int isEndOfWord;
} CompactPatriciaNode;

typedef struct
{
    CompactPatriciaNode *root;
    std::size_t nodeCount;
    std::size_t edgeCount;
    std::size_t wordCount;
    std::size_t childCapacitySum;
} CompactPatriciaTrie;

void initCompactPatriciaTrie(CompactPatriciaTrie *t);
void freeCompactPatriciaTrie(CompactPatriciaTrie *t);

void insertCompactPatriciaTrie(CompactPatriciaTrie *t, const std::string &word);
int searchCompactPatriciaTrie(const CompactPatriciaTrie *t, const std::string &word);
std::vector<std::string> autocompleteCompactPatriciaTrie(const CompactPatriciaTrie *t, const std::string &prefix, std::size_t limit = 10);
std::size_t estimateCompactPatriciaBytes(const CompactPatriciaTrie *t);
