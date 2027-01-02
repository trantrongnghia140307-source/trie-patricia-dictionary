#include "PatriciaCompact.hpp"
#include "PatriciaTrie.hpp"
#include "StandardTrie.hpp"

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

typedef std::chrono::high_resolution_clock Clock;

typedef struct
{
    std::size_t wordCount;
    std::size_t stdNodes;
    std::size_t stdEdges;
    std::size_t patNodes;
    std::size_t patEdges;
    double stdMemMB;
    double patMemMB;
    double stdInsertMs;
    double patInsertMs;
    double stdLookupMs;
    double patLookupMs;
    double stdPrefixMs;
    double patPrefixMs;
} BenchResult;

static double elapsedMs(Clock::time_point start, Clock::time_point end)
{
    return std::chrono::duration<double, std::milli>(end - start).count();
}

static std::vector<std::string> loadWords(const std::string &path)
{
    std::ifstream in(path);
    std::vector<std::string> words;
    if (!in.is_open())
    {
        return words;
    }
    std::string w;
    while (in >> w)
    {
        words.push_back(w);
    }
    return words;
}

static BenchResult runComparison(const std::vector<std::string> &words, std::size_t repeatLookup = 1)
{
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
    for (std::size_t r = 0; r < repeatLookup; ++r)
    {
        for (std::size_t i = 0; i < lookupQueries.size(); ++i)
        {
            if (searchStandardTrie(&stdTrie, lookupQueries[i]))
            {
                sink++;
            }
        }
    }
    t1 = Clock::now();
    double stdLookupMs = elapsedMs(t0, t1);

    t0 = Clock::now();
    for (std::size_t r = 0; r < repeatLookup; ++r)
    {
        for (std::size_t i = 0; i < lookupQueries.size(); ++i)
        {
            if (searchPatriciaTrie(&patTrie, lookupQueries[i]))
            {
                sink++;
            }
        }
    }
    t1 = Clock::now();
    double patLookupMs = elapsedMs(t0, t1);

    std::vector<std::string> prefixQueries;
    std::size_t targetPrefixes = 5000;
    if (words.size() < targetPrefixes)
    {
        targetPrefixes = words.size();
    }
    prefixQueries.reserve(targetPrefixes);
    std::size_t step = words.size() / targetPrefixes;
    if (step < 1)
    {
        step = 1;
    }
    for (std::size_t i = 0; i < words.size() && prefixQueries.size() < targetPrefixes; i += step)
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

    BenchResult res;
    res.wordCount = stdTrie.wordCount;
    res.stdNodes = stdTrie.nodeCount;
    res.stdEdges = stdTrie.edgeCount;
    res.patNodes = patTrie.nodeCount;
    res.patEdges = patTrie.edgeCount;
    res.stdMemMB = static_cast<double>(stdTrie.nodeCount * sizeof(StandardTrieNode)) / (1024.0 * 1024.0);
    res.patMemMB = static_cast<double>(patTrie.nodeCount * sizeof(PatriciaNode)) / (1024.0 * 1024.0);
    res.stdInsertMs = stdInsertMs;
    res.patInsertMs = patInsertMs;
    res.stdLookupMs = stdLookupMs;
    res.patLookupMs = patLookupMs;
    res.stdPrefixMs = stdPrefixMs;
    res.patPrefixMs = patPrefixMs;

    freeStandardTrie(&stdTrie);
    freePatriciaTrie(&patTrie);
    return res;
}

static void printBenchTable(const std::string &title, const BenchResult &r)
{
    double nodeRed = 100.0 * (1.0 - static_cast<double>(r.patNodes) / static_cast<double>(r.stdNodes));
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "================ " << title << " ================\n";
    std::cout << std::left << std::setw(28) << "Metric"
              << std::right << std::setw(16) << "StandardTrie"
              << std::right << std::setw(16) << "PatriciaTrie" << "\n";
    std::cout << std::string(60, '-') << "\n";
    std::cout << std::left << std::setw(28) << "Word count"
              << std::right << std::setw(16) << r.wordCount
              << std::right << std::setw(16) << r.wordCount << "\n";
    std::cout << std::left << std::setw(28) << "Node count (proxy)"
              << std::right << std::setw(16) << r.stdNodes
              << std::right << std::setw(16) << r.patNodes << "\n";
    std::cout << std::left << std::setw(28) << "Edge count (proxy)"
              << std::right << std::setw(16) << r.stdEdges
              << std::right << std::setw(16) << r.patEdges << "\n";
    std::cout << std::left << std::setw(28) << "Struct memory (bytes)"
              << std::right << std::setw(16) << (r.stdNodes * sizeof(StandardTrieNode))
              << std::right << std::setw(16) << (r.patNodes * sizeof(PatriciaNode)) << "\n";
    std::cout << std::left << std::setw(28) << "Struct memory (MB, est.)"
              << std::right << std::setw(16) << r.stdMemMB
              << std::right << std::setw(16) << r.patMemMB << "\n";
    std::cout << std::left << std::setw(28) << "Insert time (ms)"
              << std::right << std::setw(16) << r.stdInsertMs
              << std::right << std::setw(16) << r.patInsertMs << "\n";
    std::cout << std::left << std::setw(28) << "Exact lookup (ms)"
              << std::right << std::setw(16) << r.stdLookupMs
              << std::right << std::setw(16) << r.patLookupMs << "\n";
    std::cout << std::left << std::setw(28) << "Prefix search (ms)"
              << std::right << std::setw(16) << r.stdPrefixMs
              << std::right << std::setw(16) << r.patPrefixMs << "\n";
    std::cout << std::string(60, '=') << "\n";
    std::cout << "Node reduction by Patricia Trie: " << nodeRed << "%\n\n";
}

static void runOptimizationExperiment(const std::vector<std::string> &words)
{
    PatriciaTrie pat;
    CompactPatriciaTrie compact;
    initPatriciaTrie(&pat);
    initCompactPatriciaTrie(&compact);

    Clock::time_point t0 = Clock::now();
    for (std::size_t i = 0; i < words.size(); ++i)
    {
        insertPatriciaTrie(&pat, words[i]);
    }
    Clock::time_point t1 = Clock::now();
    double patInsertMs = elapsedMs(t0, t1);

    t0 = Clock::now();
    for (std::size_t i = 0; i < words.size(); ++i)
    {
        insertCompactPatriciaTrie(&compact, words[i]);
    }
    t1 = Clock::now();
    double cmpInsertMs = elapsedMs(t0, t1);

    std::vector<std::string> lookupQueries = words;
    for (std::size_t i = 0; i < words.size(); ++i)
    {
        lookupQueries.push_back(words[i] + "z");
    }

    volatile std::size_t sink = 0;
    t0 = Clock::now();
    for (std::size_t i = 0; i < lookupQueries.size(); ++i)
    {
        if (searchPatriciaTrie(&pat, lookupQueries[i]))
        {
            sink++;
        }
    }
    t1 = Clock::now();
    double patLookupMs = elapsedMs(t0, t1);

    t0 = Clock::now();
    for (std::size_t i = 0; i < lookupQueries.size(); ++i)
    {
        if (searchCompactPatriciaTrie(&compact, lookupQueries[i]))
        {
            sink++;
        }
    }
    t1 = Clock::now();
    double cmpLookupMs = elapsedMs(t0, t1);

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
        sink += autocompletePatriciaTrie(&pat, prefixQueries[i], 10).size();
    }
    t1 = Clock::now();
    double patPrefixMs = elapsedMs(t0, t1);

    t0 = Clock::now();
    for (std::size_t i = 0; i < prefixQueries.size(); ++i)
    {
        sink += autocompleteCompactPatriciaTrie(&compact, prefixQueries[i], 10).size();
    }
    t1 = Clock::now();
    double cmpPrefixMs = elapsedMs(t0, t1);
    (void)sink;

    std::size_t patBytes = pat.nodeCount * sizeof(PatriciaNode);
    std::size_t cmpBytes = estimateCompactPatriciaBytes(&compact);
    double patMemMB = static_cast<double>(patBytes) / (1024.0 * 1024.0);
    double cmpMemMB = static_cast<double>(cmpBytes) / (1024.0 * 1024.0);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "======= OPTIMIZATION EXPERIMENT (children[26] vs vector) =======\n";
    std::cout << std::left << std::setw(28) << "Metric"
              << std::right << std::setw(18) << "Patricia[26]"
              << std::right << std::setw(18) << "Compact(vector)" << "\n";
    std::cout << std::string(64, '-') << "\n";
    std::cout << std::left << std::setw(28) << "Node count"
              << std::right << std::setw(18) << pat.nodeCount
              << std::right << std::setw(18) << compact.nodeCount << "\n";
    std::cout << std::left << std::setw(28) << "Node+child memory (bytes)"
              << std::right << std::setw(18) << patBytes
              << std::right << std::setw(18) << cmpBytes << "\n";
    std::cout << std::left << std::setw(28) << "Node+child memory (MB)"
              << std::right << std::setw(18) << patMemMB
              << std::right << std::setw(18) << cmpMemMB << "\n";
    std::cout << std::left << std::setw(28) << "Insert time (ms)"
              << std::right << std::setw(18) << patInsertMs
              << std::right << std::setw(18) << cmpInsertMs << "\n";
    std::cout << std::left << std::setw(28) << "Exact lookup (ms)"
              << std::right << std::setw(18) << patLookupMs
              << std::right << std::setw(18) << cmpLookupMs << "\n";
    std::cout << std::left << std::setw(28) << "Prefix search (ms)"
              << std::right << std::setw(18) << patPrefixMs
              << std::right << std::setw(18) << cmpPrefixMs << "\n";
    std::cout << std::string(64, '=') << "\n\n";

    freePatriciaTrie(&pat);
    freeCompactPatriciaTrie(&compact);
}

static void runPrefixLengthSweep(void)
{
    int lengths[4] = {50, 100, 150, 200};
    std::cout << "=== PREFIX-LENGTH SWEEP (2,000 words, 10x exact lookup = 40,000 q) ===\n";
    std::cout << std::left << std::setw(12) << "PrefixLen"
              << std::right << std::setw(14) << "StdNodes"
              << std::right << std::setw(14) << "PatNodes"
              << std::right << std::setw(14) << "StdLookup(ms)"
              << std::right << std::setw(14) << "PatLookup(ms)"
              << std::right << std::setw(10) << "Speedup" << "\n";
    std::cout << std::string(78, '-') << "\n";
    std::cout << std::fixed << std::setprecision(2);

    for (int idx = 0; idx < 4; ++idx)
    {
        int len = lengths[idx];
        std::vector<std::string> advWords;
        std::string basePrefix(static_cast<std::size_t>(len), 'a');
        for (int i = 0; i < 2000; ++i)
        {
            std::string suf;
            int x = i;
            for (int k = 0; k < 4; ++k)
            {
                suf.push_back(static_cast<char>('a' + (x % 26)));
                x /= 26;
            }
            advWords.push_back(basePrefix + suf);
        }

        BenchResult r = runComparison(advWords, 10);
        double speedup = (r.patLookupMs > 0.0) ? (r.stdLookupMs / r.patLookupMs) : 0.0;
        std::cout << std::left << std::setw(12) << len
                  << std::right << std::setw(14) << r.stdNodes
                  << std::right << std::setw(14) << r.patNodes
                  << std::right << std::setw(14) << r.stdLookupMs
                  << std::right << std::setw(14) << r.patLookupMs
                  << std::right << std::setw(9) << speedup << "x\n";
    }
    std::cout << std::string(78, '=') << "\n\n";
}

int main(int argc, char *argv[])
{
    std::string dictPath = "data/words.txt";
    int interactive = 1;
    for (int i = 1; i < argc; ++i)
    {
        std::string arg = argv[i];
        if (arg == "--no-interactive")
        {
            interactive = 0;
        }
        else
        {
            dictPath = arg;
        }
    }

    std::vector<std::string> words = loadWords(dictPath);
    if (words.empty())
    {
        std::cerr << "Error: could not load words from '" << dictPath << "'\n";
        return 1;
    }

    std::cout << "Loaded " << words.size() << " words from " << dictPath << "\n\n";

    // T5: Sorted dictionary (25,322 words)
    BenchResult sortedRes = runComparison(words, 1);
    printBenchTable("BENCHMARK: SORTED DICTIONARY", sortedRes);

    // T6a: Shuffled dictionary (25,322 words, fixed seed)
    std::vector<std::string> shuffledWords = words;
    std::mt19937 rng(42);
    std::shuffle(shuffledWords.begin(), shuffledWords.end(), rng);
    BenchResult shuffledRes = runComparison(shuffledWords, 1);
    printBenchTable("BENCHMARK: SHUFFLED DICTIONARY", shuffledRes);

    // T6b: Adversarial input (2,000 words sharing 200-char prefix)
    std::vector<std::string> advWords;
    std::string basePrefix(200, 'a');
    for (int i = 0; i < 2000; ++i)
    {
        std::string suf;
        int x = i;
        for (int k = 0; k < 4; ++k)
        {
            suf.push_back(static_cast<char>('a' + (x % 26)));
            x /= 26;
        }
        advWords.push_back(basePrefix + suf);
    }
    BenchResult advRes = runComparison(advWords, 5);
    printBenchTable("BENCHMARK: ADVERSARIAL (200-CHAR PREFIX)", advRes);

    // Optimization experiment: fixed children[26] vs dynamic vector
    runOptimizationExperiment(words);

    // Prefix-length sweep (50 / 100 / 150 / 200 chars)
    runPrefixLengthSweep();

    if (interactive)
    {
        StandardTrie stdTrie;
        PatriciaTrie patTrie;
        initStandardTrie(&stdTrie);
        initPatriciaTrie(&patTrie);
        for (std::size_t i = 0; i < words.size(); ++i)
        {
            insertStandardTrie(&stdTrie, words[i]);
            insertPatriciaTrie(&patTrie, words[i]);
        }

        std::cout << "--- Autocomplete Demo (type a lowercase prefix, or 'exit' to quit) ---\n";
        std::string query;
        while (1)
        {
            std::cout << "Prefix> ";
            if (!(std::cin >> query) || query == "exit")
            {
                break;
            }

            Clock::time_point q0 = Clock::now();
            std::vector<std::string> stdRes = autocompleteStandardTrie(&stdTrie, query, 10);
            Clock::time_point q1 = Clock::now();
            std::vector<std::string> patRes = autocompletePatriciaTrie(&patTrie, query, 10);
            Clock::time_point q2 = Clock::now();
            (void)stdRes;

            int exact = searchPatriciaTrie(&patTrie, query);
            std::cout << "Exact match: " << (exact ? "YES" : "NO")
                      << " | Standard: " << std::setprecision(4) << elapsedMs(q0, q1) << " ms"
                      << " | Patricia: " << elapsedMs(q1, q2) << " ms\n";
            if (patRes.empty())
            {
                std::cout << "  (no suggestions)\n";
            }
            else
            {
                for (std::size_t i = 0; i < patRes.size(); ++i)
                {
                    std::cout << "  " << (i + 1) << ". " << patRes[i] << "\n";
                }
            }
        }

        freeStandardTrie(&stdTrie);
        freePatriciaTrie(&patTrie);
    }

    return 0;
}
