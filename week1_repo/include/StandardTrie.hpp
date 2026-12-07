// Bản thiết kế giao diện (tuần 1). Phần cài đặt nằm ở src/ (tuần 2).
#pragma once

#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

#define ALPHABET_SIZE 26

typedef struct StandardTrieNode
{
    struct StandardTrieNode *children[ALPHABET_SIZE];
    int isEndOfWord;
} StandardTrieNode;

typedef struct
{
    StandardTrieNode *root;
    std::size_t nodeCount;
    std::size_t edgeCount;
    std::size_t wordCount;
} StandardTrie;

void initStandardTrie(StandardTrie *t);
void freeStandardTrie(StandardTrie *t);

void insertStandardTrie(StandardTrie *t, const std::string &word);
int searchStandardTrie(const StandardTrie *t, const std::string &word);
std::vector<std::string> autocompleteStandardTrie(const StandardTrie *t, const std::string &prefix, std::size_t limit = 10);

void printStandardTrie(const StandardTrie *t, std::ostream &os);
