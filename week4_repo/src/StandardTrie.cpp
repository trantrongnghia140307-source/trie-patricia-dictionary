#include "StandardTrie.hpp"

static StandardTrieNode *createStandardNode(void)
{
    StandardTrieNode *node = new StandardTrieNode();
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        node->children[i] = NULL;
    }
    node->isEndOfWord = 0;
    return node;
}

static void destroyStandardNode(StandardTrieNode *node)
{
    if (node == NULL)
    {
        return;
    }
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        if (node->children[i] != NULL)
        {
            destroyStandardNode(node->children[i]);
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

static void collectStandardWords(
    const StandardTrieNode *node,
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
        if (node->children[i] != NULL)
        {
            current.push_back(static_cast<char>('a' + i));
            collectStandardWords(node->children[i], current, results, limit);
            current.pop_back();
            if (results.size() >= limit)
            {
                return;
            }
        }
    }
}

static void printStandardNode(
    const StandardTrieNode *node,
    const std::string &indent,
    char edgeChar,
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
        os << indent << "-> '" << edgeChar << "'" << (node->isEndOfWord ? " [END]" : "") << "\n";
    }
    std::string nextIndent = isRoot ? "  " : indent + "  ";
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        if (node->children[i] != NULL)
        {
            printStandardNode(node->children[i], nextIndent, static_cast<char>('a' + i), 0, os);
        }
    }
}

void initStandardTrie(StandardTrie *t)
{
    if (t == NULL)
    {
        return;
    }
    t->root = createStandardNode();
    t->nodeCount = 1;
    t->edgeCount = 0;
    t->wordCount = 0;
}

void freeStandardTrie(StandardTrie *t)
{
    if (t == NULL)
    {
        return;
    }
    destroyStandardNode(t->root);
    t->root = NULL;
    t->nodeCount = 0;
    t->edgeCount = 0;
    t->wordCount = 0;
}

void insertStandardTrie(StandardTrie *t, const std::string &word)
{
    if (t == NULL || t->root == NULL)
    {
        return;
    }
    if (!isValidLowerAlpha(word))
    {
        return;
    }

    StandardTrieNode *curr = t->root;
    for (std::size_t i = 0; i < word.size(); ++i)
    {
        int idx = static_cast<int>(word[i] - 'a');
        if (curr->children[idx] == NULL)
        {
            curr->children[idx] = createStandardNode();
            t->nodeCount++;
            t->edgeCount++;
        }
        curr = curr->children[idx];
    }

    if (!curr->isEndOfWord)
    {
        curr->isEndOfWord = 1;
        t->wordCount++;
    }
}

int searchStandardTrie(const StandardTrie *t, const std::string &word)
{
    if (t == NULL || t->root == NULL)
    {
        return 0;
    }
    if (!isValidLowerAlpha(word))
    {
        return 0;
    }

    const StandardTrieNode *curr = t->root;
    for (std::size_t i = 0; i < word.size(); ++i)
    {
        int idx = static_cast<int>(word[i] - 'a');
        if (curr->children[idx] == NULL)
        {
            return 0;
        }
        curr = curr->children[idx];
    }
    return curr->isEndOfWord;
}

std::vector<std::string> autocompleteStandardTrie(const StandardTrie *t, const std::string &prefix, std::size_t limit)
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

    const StandardTrieNode *curr = t->root;
    for (std::size_t i = 0; i < prefix.size(); ++i)
    {
        int idx = static_cast<int>(prefix[i] - 'a');
        if (curr->children[idx] == NULL)
        {
            return results;
        }
        curr = curr->children[idx];
    }

    std::string current = prefix;
    collectStandardWords(curr, current, results, limit);
    return results;
}

void printStandardTrie(const StandardTrie *t, std::ostream &os)
{
    if (t == NULL || t->root == NULL)
    {
        return;
    }
    printStandardNode(t->root, "", '\0', 1, os);
}
