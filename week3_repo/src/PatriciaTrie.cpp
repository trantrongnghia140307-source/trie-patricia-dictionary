#include "PatriciaTrie.hpp"

#include <algorithm>

static PatriciaNode *createPatriciaNode(const std::string &label, int isEndOfWord)
{
    PatriciaNode *node = new PatriciaNode();
    node->label = label;
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        node->children[i] = NULL;
    }
    node->isEndOfWord = isEndOfWord;
    return node;
}

static void destroyPatriciaNode(PatriciaNode *node)
{
    if (node == NULL)
    {
        return;
    }
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        if (node->children[i] != NULL)
        {
            destroyPatriciaNode(node->children[i]);
        }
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

static void collectPatriciaWords(
    const PatriciaNode *node,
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
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        const PatriciaNode *child = node->children[i];
        if (child != NULL)
        {
            std::size_t prevLen = current.size();
            current += child->label;
            collectPatriciaWords(child, current, results, limit);
            current.resize(prevLen);
            if (results.size() >= limit)
            {
                return;
            }
        }
    }
}

static void printPatriciaNode(
    const PatriciaNode *node,
    const std::string &indent,
    int isRoot,
    std::ostream &os)
{
    if (node == NULL)
    {
        return;
    }
    if (isRoot)
    {
        os << "(root)" << (node->isEndOfWord ? " [END]" : "") << "\n";
    }
    else
    {
        os << indent << "-> \"" << node->label << "\"" << (node->isEndOfWord ? " [END]" : "") << "\n";
    }
    std::string nextIndent = isRoot ? "  " : indent + "  ";
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        if (node->children[i] != NULL)
        {
            printPatriciaNode(node->children[i], nextIndent, 0, os);
        }
    }
}

void initPatriciaTrie(PatriciaTrie *t)
{
    if (t == NULL)
    {
        return;
    }
    t->root = createPatriciaNode("", 0);
    t->nodeCount = 1;
    t->edgeCount = 0;
    t->wordCount = 0;
}

void freePatriciaTrie(PatriciaTrie *t)
{
    if (t == NULL)
    {
        return;
    }
    destroyPatriciaNode(t->root);
    t->root = NULL;
    t->nodeCount = 0;
    t->edgeCount = 0;
    t->wordCount = 0;
}

void insertPatriciaTrie(PatriciaTrie *t, const std::string &word)
{
    if (t == NULL || t->root == NULL)
    {
        return;
    }
    if (!isValidLowerAlpha(word))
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

    PatriciaNode *curr = t->root;
    std::size_t idx = 0;

    while (idx < word.size())
    {
        int branchIdx = static_cast<int>(word[idx] - 'a');
        PatriciaNode *child = curr->children[branchIdx];

        if (child == NULL)
        {
            curr->children[branchIdx] = createPatriciaNode(word.substr(idx), 1);
            t->nodeCount++;
            t->edgeCount++;
            t->wordCount++;
            return;
        }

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
            PatriciaNode *splitNode = createPatriciaNode(child->label.substr(0, lcp), 0);
            t->nodeCount++;

            child->label = child->label.substr(lcp);
            int oldChildBranch = static_cast<int>(child->label[0] - 'a');
            splitNode->children[oldChildBranch] = child;
            t->edgeCount++;

            curr->children[branchIdx] = splitNode;

            if (idx + lcp == word.size())
            {
                splitNode->isEndOfWord = 1;
                t->wordCount++;
            }
            else
            {
                std::string remain = word.substr(idx + lcp);
                int newBranch = static_cast<int>(remain[0] - 'a');
                splitNode->children[newBranch] = createPatriciaNode(remain, 1);
                t->nodeCount++;
                t->edgeCount++;
                t->wordCount++;
            }
            return;
        }
    }
}

int searchPatriciaTrie(const PatriciaTrie *t, const std::string &word)
{
    if (t == NULL || t->root == NULL)
    {
        return 0;
    }
    if (!isValidLowerAlpha(word))
    {
        return 0;
    }
    if (word.empty())
    {
        return t->root->isEndOfWord;
    }

    const PatriciaNode *curr = t->root;
    std::size_t idx = 0;

    while (idx < word.size())
    {
        int branchIdx = static_cast<int>(word[idx] - 'a');
        const PatriciaNode *child = curr->children[branchIdx];
        if (child == NULL)
        {
            return 0;
        }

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

std::vector<std::string> autocompletePatriciaTrie(const PatriciaTrie *t, const std::string &prefix, std::size_t limit)
{
    std::vector<std::string> results;
    if (t == NULL || t->root == NULL || limit == 0)
    {
        return results;
    }
    if (!isValidLowerAlpha(prefix))
    {
        return results;
    }

    if (prefix.empty())
    {
        std::string current;
        collectPatriciaWords(t->root, current, results, limit);
        return results;
    }

    const PatriciaNode *curr = t->root;
    std::size_t idx = 0;

    while (idx < prefix.size())
    {
        int branchIdx = static_cast<int>(prefix[idx] - 'a');
        const PatriciaNode *child = curr->children[branchIdx];
        if (child == NULL)
        {
            return results;
        }

        std::size_t lcp = commonPrefixLen(prefix, idx, child->label);
        if (idx + lcp == prefix.size())
        {
            std::string current = prefix.substr(0, idx) + child->label;
            collectPatriciaWords(child, current, results, limit);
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

void printPatriciaTrie(const PatriciaTrie *t, std::ostream &os)
{
    if (t == NULL || t->root == NULL)
    {
        return;
    }
    printPatriciaNode(t->root, "", 1, os);
}
