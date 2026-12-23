#include "PatriciaTrie.hpp"
#include "StandardTrie.hpp"

#include <cassert>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

static void testWeek1SevenWords(void)
{
    std::cout << "=== Test 1a: Week-1 Hand-Traceable Example (7 words) ===\n";
    std::vector<std::string> words = {"car", "card", "care", "cat", "dog", "door", "dot"};

    StandardTrie stdTrie;
    PatriciaTrie patTrie;
    initStandardTrie(&stdTrie);
    initPatriciaTrie(&patTrie);

    for (std::size_t i = 0; i < words.size(); ++i)
    {
        insertStandardTrie(&stdTrie, words[i]);
        insertPatriciaTrie(&patTrie, words[i]);
    }

    assert(stdTrie.wordCount == 7);
    assert(patTrie.wordCount == 7);
    assert(stdTrie.nodeCount == 13 && stdTrie.edgeCount == 12);
    assert(patTrie.nodeCount == 10 && patTrie.edgeCount == 9);

    assert(searchPatriciaTrie(&patTrie, "card") == 1);
    assert(searchPatriciaTrie(&patTrie, "ca") == 0);

    std::vector<std::string> expectedCa = {"car", "card", "care", "cat"};
    assert(autocompleteStandardTrie(&stdTrie, "ca", 10) == expectedCa);
    assert(autocompletePatriciaTrie(&patTrie, "ca", 10) == expectedCa);
    assert(autocompletePatriciaTrie(&patTrie, "doo", 10) == std::vector<std::string>{"door"});

    std::cout << "StandardTrie nodes=" << stdTrie.nodeCount << ", edges=" << stdTrie.edgeCount << "\n";
    std::cout << "PatriciaTrie nodes=" << patTrie.nodeCount << ", edges=" << patTrie.edgeCount << "\n";
    std::cout << "PASSED\n\n";

    freeStandardTrie(&stdTrie);
    freePatriciaTrie(&patTrie);
}

static void testHandTraceableExample(void)
{
    std::cout << "=== Test 1b: Hand-Traceable Example (data/small.txt, 10 words) ===\n";
    std::ifstream in("data/small.txt");
    assert(in.is_open() && "Failed to open data/small.txt");

    StandardTrie stdTrie;
    PatriciaTrie patTrie;
    initStandardTrie(&stdTrie);
    initPatriciaTrie(&patTrie);

    std::vector<std::string> words;
    std::string w;
    while (in >> w)
    {
        words.push_back(w);
        insertStandardTrie(&stdTrie, w);
        insertPatriciaTrie(&patTrie, w);
    }

    assert(stdTrie.wordCount == 10);
    assert(patTrie.wordCount == 10);

    for (std::size_t i = 0; i < words.size(); ++i)
    {
        assert(searchStandardTrie(&stdTrie, words[i]) == 1);
        assert(searchPatriciaTrie(&patTrie, words[i]) == 1);
    }
    assert(searchStandardTrie(&stdTrie, "ca") == 0);
    assert(searchPatriciaTrie(&patTrie, "ca") == 0);
    assert(searchStandardTrie(&stdTrie, "cars") == 0);
    assert(searchPatriciaTrie(&patTrie, "cars") == 0);
    assert(searchStandardTrie(&stdTrie, "do") == 0);
    assert(searchPatriciaTrie(&patTrie, "do") == 0);

    std::vector<std::string> expectedCa = {"car", "card", "care", "cat"};
    assert(autocompleteStandardTrie(&stdTrie, "ca", 10) == expectedCa);
    assert(autocompletePatriciaTrie(&patTrie, "ca", 10) == expectedCa);

    std::vector<std::string> expectedApp = {"app", "apple", "apply"};
    assert(autocompleteStandardTrie(&stdTrie, "app", 10) == expectedApp);
    assert(autocompletePatriciaTrie(&patTrie, "app", 10) == expectedApp);

    assert(stdTrie.nodeCount == 19);
    assert(stdTrie.edgeCount == 18);
    assert(patTrie.nodeCount == 14);
    assert(patTrie.edgeCount == 13);

    std::cout << "StandardTrie nodes=" << stdTrie.nodeCount << ", edges=" << stdTrie.edgeCount << "\n";
    std::cout << "PatriciaTrie nodes=" << patTrie.nodeCount << ", edges=" << patTrie.edgeCount << "\n";
    std::cout << "\n[StandardTrie structure]\n";
    printStandardTrie(&stdTrie, std::cout);
    std::cout << "\n[PatriciaTrie structure]\n";
    printPatriciaTrie(&patTrie, std::cout);
    std::cout << "PASSED\n\n";

    freeStandardTrie(&stdTrie);
    freePatriciaTrie(&patTrie);
}

static void testEdgeCases(void)
{
    std::cout << "=== Test 2: Edge Cases ===\n";

    // 1. Empty trie
    {
        StandardTrie s;
        PatriciaTrie p;
        initStandardTrie(&s);
        initPatriciaTrie(&p);

        assert(s.nodeCount == 1 && s.edgeCount == 0 && s.wordCount == 0);
        assert(p.nodeCount == 1 && p.edgeCount == 0 && p.wordCount == 0);
        assert(!searchStandardTrie(&s, "") && !searchPatriciaTrie(&p, ""));
        assert(!searchStandardTrie(&s, "abc") && !searchPatriciaTrie(&p, "abc"));
        assert(autocompleteStandardTrie(&s, "", 10).empty());
        assert(autocompletePatriciaTrie(&p, "", 10).empty());

        freeStandardTrie(&s);
        freePatriciaTrie(&p);
    }

    // 2. Single element & empty string
    {
        StandardTrie s;
        PatriciaTrie p;
        initStandardTrie(&s);
        initPatriciaTrie(&p);

        insertStandardTrie(&s, "");
        insertPatriciaTrie(&p, "");
        assert(searchStandardTrie(&s, "") && searchPatriciaTrie(&p, ""));
        assert(s.wordCount == 1 && p.wordCount == 1);

        insertStandardTrie(&s, "hello");
        insertPatriciaTrie(&p, "hello");
        assert(searchStandardTrie(&s, "hello") && searchPatriciaTrie(&p, "hello"));
        assert(s.nodeCount == 6);
        assert(p.nodeCount == 2);
        assert(autocompletePatriciaTrie(&p, "hel", 10) == std::vector<std::string>{"hello"});

        freeStandardTrie(&s);
        freePatriciaTrie(&p);
    }

    // 3. All-duplicate insertions
    {
        StandardTrie s;
        PatriciaTrie p;
        initStandardTrie(&s);
        initPatriciaTrie(&p);

        for (int i = 0; i < 100; ++i)
        {
            insertStandardTrie(&s, "duplicate");
            insertPatriciaTrie(&p, "duplicate");
        }
        assert(s.wordCount == 1 && p.wordCount == 1);
        assert(s.nodeCount == 10 && p.nodeCount == 2);

        freeStandardTrie(&s);
        freePatriciaTrie(&p);
    }

    // 4. Adversarial input: 500-char shared prefix + 2 branches
    {
        StandardTrie s;
        PatriciaTrie p;
        initStandardTrie(&s);
        initPatriciaTrie(&p);

        std::string longPrefix(500, 'a');
        std::string w1 = longPrefix + "b";
        std::string w2 = longPrefix + "c";

        insertStandardTrie(&s, w1);
        insertStandardTrie(&s, w2);
        insertPatriciaTrie(&p, w1);
        insertPatriciaTrie(&p, w2);

        assert(searchStandardTrie(&s, w1) && searchStandardTrie(&s, w2) && !searchStandardTrie(&s, longPrefix));
        assert(searchPatriciaTrie(&p, w1) && searchPatriciaTrie(&p, w2) && !searchPatriciaTrie(&p, longPrefix));
        assert(s.nodeCount == 503);
        assert(p.nodeCount == 4);
        assert(autocompleteStandardTrie(&s, longPrefix, 10) == autocompletePatriciaTrie(&p, longPrefix, 10));

        std::cout << "Adversarial 500-char prefix: StandardTrie nodes=" << s.nodeCount
                  << ", PatriciaTrie nodes=" << p.nodeCount << "\n";

        freeStandardTrie(&s);
        freePatriciaTrie(&p);
    }

    std::cout << "PASSED\n\n";
}

static void testLargeScaleCorrectness(void)
{
    std::cout << "=== Test 3: Large-Scale Correctness (data/words.txt) ===\n";
    std::ifstream in("data/words.txt");
    assert(in.is_open() && "Failed to open data/words.txt");

    StandardTrie s;
    PatriciaTrie p;
    initStandardTrie(&s);
    initPatriciaTrie(&p);

    std::vector<std::string> words;
    std::string w;
    while (in >> w)
    {
        words.push_back(w);
        insertStandardTrie(&s, w);
        insertPatriciaTrie(&p, w);
    }

    assert(words.size() >= 20000);
    assert(s.wordCount == words.size());
    assert(p.wordCount == words.size());

    for (std::size_t i = 0; i < words.size(); ++i)
    {
        assert(searchStandardTrie(&s, words[i]) == 1);
        assert(searchPatriciaTrie(&p, words[i]) == 1);
    }

    std::vector<std::string> prefixes = {"a", "app", "com", "pre", "un", "zzz"};
    for (std::size_t i = 0; i < prefixes.size(); ++i)
    {
        std::vector<std::string> r1 = autocompleteStandardTrie(&s, prefixes[i], 10);
        std::vector<std::string> r2 = autocompletePatriciaTrie(&p, prefixes[i], 10);
        assert(r1 == r2);
        assert(r1.size() <= 10);
    }

    std::cout << "Verified " << words.size() << " words across both tries.\n";
    std::cout << "StandardTrie: nodes=" << s.nodeCount << ", edges=" << s.edgeCount << "\n";
    std::cout << "PatriciaTrie: nodes=" << p.nodeCount << ", edges=" << p.edgeCount << "\n";
    std::cout << "PASSED\n";

    freeStandardTrie(&s);
    freePatriciaTrie(&p);
}

static void testOracleComparison(void)
{
    std::cout << "=== Test 4: Independent Oracle (std::set) Verification ===\n";
    std::ifstream in("data/words.txt");
    assert(in.is_open() && "Failed to open data/words.txt");

    std::set<std::string> oracle;
    StandardTrie s;
    PatriciaTrie p;
    initStandardTrie(&s);
    initPatriciaTrie(&p);

    std::vector<std::string> words;
    std::string w;
    while (in >> w)
    {
        words.push_back(w);
        oracle.insert(w);
        insertStandardTrie(&s, w);
        insertPatriciaTrie(&p, w);
    }

    // Verify exact search (hits + misses) against std::set oracle
    std::size_t step = words.size() / 5000;
    if (step < 1)
    {
        step = 1;
    }
    std::size_t checkedQueries = 0;
    for (std::size_t i = 0; i < words.size(); i += step)
    {
        int expectedHit = oracle.count(words[i]) ? 1 : 0;
        assert(searchStandardTrie(&s, words[i]) == expectedHit);
        assert(searchPatriciaTrie(&p, words[i]) == expectedHit);

        std::string miss = words[i] + "z";
        int expectedMiss = oracle.count(miss) ? 1 : 0;
        assert(searchStandardTrie(&s, miss) == expectedMiss);
        assert(searchPatriciaTrie(&p, miss) == expectedMiss);
        checkedQueries += 2;
    }

    // Verify autocomplete (limit 10) against std::set::lower_bound
    std::size_t prefStep = words.size() / 500;
    if (prefStep < 1)
    {
        prefStep = 1;
    }
    std::size_t checkedPrefixes = 0;
    for (std::size_t i = 0; i < words.size(); i += prefStep)
    {
        std::string pref = words[i].substr(0, words[i].size() >= 3 ? 3 : words[i].size());
        std::vector<std::string> expected;
        for (std::set<std::string>::const_iterator it = oracle.lower_bound(pref);
             it != oracle.end() && expected.size() < 10;
             ++it)
        {
            if (it->compare(0, pref.size(), pref) != 0)
            {
                break;
            }
            expected.push_back(*it);
        }
        assert(autocompleteStandardTrie(&s, pref, 10) == expected);
        assert(autocompletePatriciaTrie(&p, pref, 10) == expected);
        checkedPrefixes++;
    }

    std::cout << "Verified " << checkedQueries << " exact queries and "
              << checkedPrefixes << " prefix queries against std::set oracle.\n";
    std::cout << "PASSED\n";

    freeStandardTrie(&s);
    freePatriciaTrie(&p);
}

int main(void)
{
    testWeek1SevenWords();
    testHandTraceableExample();
    testEdgeCases();
    testLargeScaleCorrectness();
    testOracleComparison();
    std::cout << "\nALL TESTS PASSED!\n";
    return 0;
}
