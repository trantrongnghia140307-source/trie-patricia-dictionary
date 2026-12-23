#include "PatriciaTrie.hpp"
#include "StandardTrie.hpp"

#include <chrono>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

typedef std::chrono::high_resolution_clock Clock;

static double elapsedMs(Clock::time_point start, Clock::time_point end)
{
    return std::chrono::duration<double, std::milli>(end - start).count();
}

static double elapsedUs(Clock::time_point start, Clock::time_point end)
{
    return std::chrono::duration<double, std::micro>(end - start).count();
}

static std::string jsonEscape(const std::string &s)
{
    std::string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size(); ++i)
    {
        char c = s[i];
        if (c == '"')
        {
            out += "\\\"";
        }
        else if (c == '\\')
        {
            out += "\\\\";
        }
        else
        {
            out += c;
        }
    }
    return out;
}

static void writeStringArray(std::ostream &os, const std::vector<std::string> &items)
{
    os << "[";
    for (std::size_t i = 0; i < items.size(); ++i)
    {
        if (i > 0)
        {
            os << ",";
        }
        os << "\"" << jsonEscape(items[i]) << "\"";
    }
    os << "]";
}

static void writeStdNodeJson(std::ostream &os, const StandardTrieNode *node, const std::string &label)
{
    os << "{\"label\":\"" << jsonEscape(label) << "\",\"end\":" << (node->isEndOfWord ? "true" : "false") << ",\"children\":[";
    int first = 1;
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        if (node->children[i] != NULL)
        {
            if (!first)
            {
                os << ",";
            }
            first = 0;
            std::string ch(1, static_cast<char>('a' + i));
            writeStdNodeJson(os, node->children[i], ch);
        }
    }
    os << "]}";
}

static void writePatNodeJson(std::ostream &os, const PatriciaNode *node, const std::string &label)
{
    os << "{\"label\":\"" << jsonEscape(label) << "\",\"end\":" << (node->isEndOfWord ? "true" : "false") << ",\"children\":[";
    int first = 1;
    for (int i = 0; i < ALPHABET_SIZE; ++i)
    {
        if (node->children[i] != NULL)
        {
            if (!first)
            {
                os << ",";
            }
            first = 0;
            writePatNodeJson(os, node->children[i], node->children[i]->label);
        }
    }
    os << "]}";
}

static std::string sanitizeLowerAlpha(const std::string &raw)
{
    std::string clean;
    for (std::size_t i = 0; i < raw.size(); ++i)
    {
        unsigned char c = static_cast<unsigned char>(raw[i]);
        if (c >= 'A' && c <= 'Z')
        {
            clean.push_back(static_cast<char>(c - 'A' + 'a'));
        }
        else if (c >= 'a' && c <= 'z')
        {
            clean.push_back(static_cast<char>(c));
        }
    }
    return clean;
}

int main(void)
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::ifstream in("data/words.txt");
    if (!in.is_open())
    {
        std::cout << "{\"error\":\"Cannot open data/words.txt\"}\n" << std::flush;
        return 1;
    }

    std::vector<std::string> words;
    std::string w;
    while (in >> w)
    {
        words.push_back(w);
    }

    StandardTrie stdTrie;
    PatriciaTrie patTrie;
    initStandardTrie(&stdTrie);
    initPatriciaTrie(&patTrie);

    Clock::time_point t0 = Clock::now();
    for (std::size_t i = 0; i < words.size(); ++i)
    {
        insertStandardTrie(&stdTrie, words[i]);
    }
    Clock::time_point t1 = Clock::now();
    double stdInsertMs = elapsedMs(t0, t1);

    t0 = Clock::now();
    for (std::size_t i = 0; i < words.size(); ++i)
    {
        insertPatriciaTrie(&patTrie, words[i]);
    }
    t1 = Clock::now();
    double patInsertMs = elapsedMs(t0, t1);

    std::vector<std::string> lookupQueries = words;
    for (std::size_t i = 0; i < words.size(); ++i)
    {
        lookupQueries.push_back(words[i] + "z");
    }

    volatile std::size_t sink = 0;
    t0 = Clock::now();
    for (std::size_t i = 0; i < lookupQueries.size(); ++i)
    {
        if (searchStandardTrie(&stdTrie, lookupQueries[i]))
        {
            sink++;
        }
    }
    t1 = Clock::now();
    double stdLookupMs = elapsedMs(t0, t1);

    t0 = Clock::now();
    for (std::size_t i = 0; i < lookupQueries.size(); ++i)
    {
        if (searchPatriciaTrie(&patTrie, lookupQueries[i]))
        {
            sink++;
        }
    }
    t1 = Clock::now();
    double patLookupMs = elapsedMs(t0, t1);

    std::vector<std::string> prefixQueries;
    std::size_t step = words.size() / 5000;
    if (step < 1)
    {
        step = 1;
    }
    for (std::size_t i = 0; i < words.size() && prefixQueries.size() < 5000; i += step)
    {
        std::size_t len = 2 + (i % 3);
        if (len > words[i].size())
        {
            len = words[i].size();
        }
        prefixQueries.push_back(words[i].substr(0, len));
    }

    t0 = Clock::now();
    for (std::size_t i = 0; i < prefixQueries.size(); ++i)
    {
        sink += autocompleteStandardTrie(&stdTrie, prefixQueries[i], 10).size();
    }
    t1 = Clock::now();
    double stdPrefixMs = elapsedMs(t0, t1);

    t0 = Clock::now();
    for (std::size_t i = 0; i < prefixQueries.size(); ++i)
    {
        sink += autocompletePatriciaTrie(&patTrie, prefixQueries[i], 10).size();
    }
    t1 = Clock::now();
    double patPrefixMs = elapsedMs(t0, t1);
    (void)sink;

    double stdMemMB = static_cast<double>(stdTrie.nodeCount * sizeof(StandardTrieNode)) / (1024.0 * 1024.0);
    double patMemMB = static_cast<double>(patTrie.nodeCount * sizeof(PatriciaNode)) / (1024.0 * 1024.0);

    std::cout << std::fixed << std::setprecision(2)
              << "{\"ready\":true,\"benchmark\":{"
              << "\"words\":" << words.size()
              << ",\"stdNodes\":" << stdTrie.nodeCount
              << ",\"patNodes\":" << patTrie.nodeCount
              << ",\"stdEdges\":" << stdTrie.edgeCount
              << ",\"patEdges\":" << patTrie.edgeCount
              << ",\"stdMemMB\":" << stdMemMB
              << ",\"patMemMB\":" << patMemMB
              << ",\"stdInsertMs\":" << stdInsertMs
              << ",\"patInsertMs\":" << patInsertMs
              << ",\"stdLookupMs\":" << stdLookupMs
              << ",\"patLookupMs\":" << patLookupMs
              << ",\"stdPrefixMs\":" << stdPrefixMs
              << ",\"patPrefixMs\":" << patPrefixMs
              << "}}\n" << std::flush;

    std::string line;
    while (std::getline(std::cin, line))
    {
        if (line.rfind("QUERY ", 0) == 0)
        {
            std::string prefix = sanitizeLowerAlpha(line.substr(6));
            Clock::time_point q0 = Clock::now();
            std::vector<std::string> stdRes = autocompleteStandardTrie(&stdTrie, prefix, 10);
            Clock::time_point q1 = Clock::now();
            std::vector<std::string> patRes = autocompletePatriciaTrie(&patTrie, prefix, 10);
            Clock::time_point q2 = Clock::now();
            (void)stdRes;
            int exact = (!prefix.empty() && searchPatriciaTrie(&patTrie, prefix));

            std::cout << std::fixed << std::setprecision(2)
                      << "{\"prefix\":\"" << jsonEscape(prefix)
                      << "\",\"exact\":" << (exact ? "true" : "false")
                      << ",\"stdUs\":" << elapsedUs(q0, q1)
                      << ",\"patUs\":" << elapsedUs(q1, q2)
                      << ",\"suggestions\":";
            writeStringArray(std::cout, patRes);
            std::cout << "}\n" << std::flush;
        }
        else if (line.rfind("TREE ", 0) == 0)
        {
            StandardTrie smallStd;
            PatriciaTrie smallPat;
            initStandardTrie(&smallStd);
            initPatriciaTrie(&smallPat);

            std::istringstream iss(line.substr(5));
            std::string token;
            int count = 0;
            while (iss >> token && count < 30)
            {
                std::string clean = sanitizeLowerAlpha(token);
                if (!clean.empty())
                {
                    insertStandardTrie(&smallStd, clean);
                    insertPatriciaTrie(&smallPat, clean);
                    count++;
                }
            }
            std::cout << "{\"stdNodes\":" << smallStd.nodeCount
                      << ",\"stdEdges\":" << smallStd.edgeCount
                      << ",\"patNodes\":" << smallPat.nodeCount
                      << ",\"patEdges\":" << smallPat.edgeCount
                      << ",\"stdTree\":";
            writeStdNodeJson(std::cout, smallStd.root, "(root)");
            std::cout << ",\"patTree\":";
            writePatNodeJson(std::cout, smallPat.root, "(root)");
            std::cout << "}\n" << std::flush;

            freeStandardTrie(&smallStd);
            freePatriciaTrie(&smallPat);
        }
    }

    freeStandardTrie(&stdTrie);
    freePatriciaTrie(&patTrie);
    return 0;
}
