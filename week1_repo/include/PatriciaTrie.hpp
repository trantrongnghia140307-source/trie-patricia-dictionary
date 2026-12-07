// Bản thiết kế giao diện (tuần 1). Phần cài đặt nằm ở src/ (tuần 2).
#pragma once

#include <cstddef>
#include <ostream>
#include <string>
#include <vector>

#define ALPHABET_SIZE 26

typedef struct PatriciaNode
{
    std::string label;
    struct PatriciaNode *children[ALPHABET_SIZE];
    int isEndOfWord;
} PatriciaNode;

typedef struct
{
    PatriciaNode *root;
    std::size_t nodeCount;
    std::size_t edgeCount;
    std::size_t wordCount;
} PatriciaTrie;

void initPatriciaTrie(PatriciaTrie *t);
void freePatriciaTrie(PatriciaTrie *t);

void insertPatriciaTrie(PatriciaTrie *t, const std::string &word);
int searchPatriciaTrie(const PatriciaTrie *t, const std::string &word);
std::vector<std::string> autocompletePatriciaTrie(const PatriciaTrie *t, const std::string &prefix, std::size_t limit = 10);

void printPatriciaTrie(const PatriciaTrie *t, std::ostream &os);
