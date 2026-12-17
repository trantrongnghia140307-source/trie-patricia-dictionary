#include "PatriciaTrie.hpp"
#include "StandardTrie.hpp"

#include <cassert>
#include <fstream>
#include <iostream>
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

    // 3b. Invalid characters (outside a-z) are ignored
    {
        StandardTrie s;
        PatriciaTrie p;
        initStandardTrie(&s);
        initPatriciaTrie(&p);

        const char *bad[] = {"ab1", "Cat", "a-b", "hello world"};
        for (int i = 0; i < 4; ++i)
        {
            insertStandardTrie(&s, bad[i]);
            insertPatriciaTrie(&p, bad[i]);
            assert(!searchStandardTrie(&s, bad[i]) && !searchPatriciaTrie(&p, bad[i]));
        }
        assert(s.wordCount == 0 && p.wordCount == 0);
        assert(s.nodeCount == 1 && p.nodeCount == 1);

        insertStandardTrie(&s, "cat");
        insertPatriciaTrie(&p, "cat");
        assert(searchStandardTrie(&s, "cat") && searchPatriciaTrie(&p, "cat"));
        assert(s.wordCount == 1 && p.wordCount == 1);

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

int main(void)
{
    testWeek1SevenWords();
    testHandTraceableExample();
    testEdgeCases();
    std::cout << "\nALL WEEK-2 TESTS PASSED!\n";
    return 0;
}
