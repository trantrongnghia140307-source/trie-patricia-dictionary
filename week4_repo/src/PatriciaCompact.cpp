#include "PatriciaCompact.hpp"

#include <algorithm>

static CompactPatriciaNode *createCompactNode(const std::string &label, int isEndOfWord)
{
    CompactPatriciaNode *node = new CompactPatriciaNode();
    node->label = label;
    node->isEndOfWord = isEndOfWord;
    return node;
}

static void destroyCompactNode(CompactPatriciaNode *node)
{
    if (node == NULL)
    {
        return;
    }
    for (std::size_t i = 0; i < node->children.size(); ++i)
    {
        destroyCompactNode(node->children[i]);
    }
    delete node;
}

static int isValidLowerAlpha(const std::string &s)
{
    for (std::size_t i = 0; i < s.size(); ++i)
    {
        unsigned char ch = static_cast<unsigned char>(s[i]);
        if (ch < 'a' || ch > 'z')
        {
            return 0;
        }
    }
    return 1;
}

static std::size_t commonPrefixLen(const std::string &a, std::size_t aStart, const std::string &b)
{
    std::size_t len = 0;
    std::size_t maxLen = std::min(a.size() - aStart, b.size());
    while (len < maxLen && a[aStart + len] == b[len])
    {
        len++;
    }
    return len;
}

static int findChildIndex(const CompactPatriciaNode *node, char firstChar)
{
    for (std::size_t i = 0; i < node->children.size(); ++i)
    {
        if (node->children[i]->label[0] == firstChar)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

static void insertChildSorted(CompactPatriciaNode *parent, CompactPatriciaNode *child)
{
    char key = child->label[0];
    std::size_t pos = 0;
    while (pos < parent->children.size() && parent->children[pos]->label[0] < key)
    {
        pos++;
    }
    parent->children.insert(parent->children.begin() + static_cast<std::ptrdiff_t>(pos), child);
}

static void collectCompactWords(
    const CompactPatriciaNode *node,
    std::string &current,
    std::vector<std::string> &results,
    std::size_t limit)
{
    if (node == NULL || results.size() >= limit)
    {
        return;
    }
    if (node->isEndOfWord)
    {
        results.push_back(current);
        if (results.size() >= limit)
        {
            return;
        }
    }
    for (std::size_t i = 0; i < node->children.size(); ++i)
    {
        const CompactPatriciaNode *child = node->children[i];
        std::size_t prevLen = current.size();
        current += child->label;
        collectCompactWords(child, current, results, limit);
        current.resize(prevLen);
        if (results.size() >= limit)
        {
            return;
        }
    }
}

static void sumChildStorage(const CompactPatriciaNode *node, std::size_t &totalBytes)
{
    if (node == NULL)
    {
        return;
    }
    totalBytes += sizeof(CompactPatriciaNode) + node->children.capacity() * sizeof(CompactPatriciaNode *);
    for (std::size_t i = 0; i < node->children.size(); ++i)
    {
        sumChildStorage(node->children[i], totalBytes);
    }
}

void initCompactPatriciaTrie(CompactPatriciaTrie *t)
{
    if (t == NULL)
    {
        return;
    }
    t->root = createCompactNode("", 0);
    t->nodeCount = 1;
    t->edgeCount = 0;
    t->wordCount = 0;
    t->childCapacitySum = 0;
}

void freeCompactPatriciaTrie(CompactPatriciaTrie *t)
{
    if (t == NULL)
    {
        return;
    }
    destroyCompactNode(t->root);
    t->root = NULL;
    t->nodeCount = 0;
    t->edgeCount = 0;
    t->wordCount = 0;
    t->childCapacitySum = 0;
}

void insertCompactPatriciaTrie(CompactPatriciaTrie *t, const std::string &word)
{
    if (t == NULL || t->root == NULL || !isValidLowerAlpha(word))
    {
        return;
    }
    if (word.empty())
    {
        if (!t->root->isEndOfWord)
        {
            t->root->isEndOfWord = 1;
            t->wordCount++;
        }
        return;
    }

    CompactPatriciaNode *curr = t->root;
    std::size_t idx = 0;

    while (idx < word.size())
    {
        int childIdx = findChildIndex(curr, word[idx]);
        if (childIdx < 0)
        {
            insertChildSorted(curr, createCompactNode(word.substr(idx), 1));
            t->nodeCount++;
            t->edgeCount++;
            t->wordCount++;
            return;
        }

        CompactPatriciaNode *child = curr->children[static_cast<std::size_t>(childIdx)];
        std::size_t lcp = commonPrefixLen(word, idx, child->label);

        if (lcp == child->label.size())
        {
            idx += lcp;
            curr = child;
            if (idx == word.size())
            {
                if (!curr->isEndOfWord)
                {
                    curr->isEndOfWord = 1;
                    t->wordCount++;
                }
                return;
            }
        }
        else
        {
            CompactPatriciaNode *splitNode = createCompactNode(child->label.substr(0, lcp), 0);
            t->nodeCount++;

            child->label = child->label.substr(lcp);
            insertChildSorted(splitNode, child);
            t->edgeCount++;

            curr->children[static_cast<std::size_t>(childIdx)] = splitNode;

            if (idx + lcp == word.size())
            {
                splitNode->isEndOfWord = 1;
                t->wordCount++;
            }
            else
            {
                insertChildSorted(splitNode, createCompactNode(word.substr(idx + lcp), 1));
                t->nodeCount++;
                t->edgeCount++;
                t->wordCount++;
            }
            return;
        }
    }
}

int searchCompactPatriciaTrie(const CompactPatriciaTrie *t, const std::string &word)
{
    if (t == NULL || t->root == NULL || !isValidLowerAlpha(word))
    {
        return 0;
    }
    if (word.empty())
    {
        return t->root->isEndOfWord;
    }

    const CompactPatriciaNode *curr = t->root;
    std::size_t idx = 0;

    while (idx < word.size())
    {
        int childIdx = findChildIndex(curr, word[idx]);
        if (childIdx < 0)
        {
            return 0;
        }
        const CompactPatriciaNode *child = curr->children[static_cast<std::size_t>(childIdx)];
        if (word.size() - idx < child->label.size())
        {
            return 0;
        }
        if (word.compare(idx, child->label.size(), child->label) != 0)
        {
            return 0;
        }
        idx += child->label.size();
        curr = child;
    }
    return curr->isEndOfWord;
}

std::vector<std::string> autocompleteCompactPatriciaTrie(const CompactPatriciaTrie *t, const std::string &prefix, std::size_t limit)
{
    std::vector<std::string> results;
    if (t == NULL || t->root == NULL || limit == 0 || !isValidLowerAlpha(prefix))
    {
        return results;
    }
    if (prefix.empty())
    {
        std::string current;
        collectCompactWords(t->root, current, results, limit);
        return results;
    }

    const CompactPatriciaNode *curr = t->root;
    std::size_t idx = 0;

    while (idx < prefix.size())
    {
        int childIdx = findChildIndex(curr, prefix[idx]);
        if (childIdx < 0)
        {
            return results;
        }
        const CompactPatriciaNode *child = curr->children[static_cast<std::size_t>(childIdx)];
        std::size_t lcp = commonPrefixLen(prefix, idx, child->label);
        if (idx + lcp == prefix.size())
        {
            std::string current = prefix.substr(0, idx) + child->label;
            collectCompactWords(child, current, results, limit);
            return results;
        }
        else if (lcp == child->label.size())
        {
            idx += lcp;
            curr = child;
        }
        else
        {
            return results;
        }
    }
    return results;
}

std::size_t estimateCompactPatriciaBytes(const CompactPatriciaTrie *t)
{
    if (t == NULL || t->root == NULL)
    {
        return 0;
    }
    std::size_t totalBytes = 0;
    sumChildStorage(t->root, totalBytes);
    return totalBytes;
}
