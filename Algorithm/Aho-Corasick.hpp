#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <queue>
#include <memory>

using namespace std;

struct Match {
    std::string word;
    int index;
};

struct ACNode{
    unordered_map<char, shared_ptr<ACNode>> children;
    shared_ptr<ACNode> fail = nullptr;
    shared_ptr<ACNode> dictlink = nullptr;
    string word = "";
};

class AhoCorasick{
    private:
        shared_ptr<ACNode> root;
    public:
        AhoCorasick();
        void build();
        void insert(const string& word);
        vector<Match> search(const string& text);
        int getmatchingWords();
};