#include "Aho-Corasick.hpp"

using namespace std;


AhoCorasick::AhoCorasick(){
    root = make_shared<ACNode>();
}

void AhoCorasick::build(){
    queue<shared_ptr<ACNode>> queue;

    for(auto const&[ch, child] : root->children){
        child->fail = root;
        queue.push(child);
    }

    while(queue.size() > 0){
        auto curr = queue.front();
        queue.pop();

        for(auto const&[ch, child] : curr->children){
            auto fails = curr->fail;

            while(fails && (fails->children.find(ch) == fails->children.end())){
                fails = fails->fail;
            }

            child->fail = fails ? fails->children[ch] : root;

            if (!child->fail->word.empty()) {
                    child->dictlink = child->fail;
                } else {
                    child->dictlink = child->fail->dictlink;
                }

            queue.push(child);
        }
    }
}


void AhoCorasick::insert(const string& word){
    auto node = root;

    for(char c : word){
        if(node->children.find(c) == node->children.end()){
            node->children[c] = make_shared<ACNode>();
        }
        node = node->children[c];
    }

    node->word = word;
}


vector<Match> AhoCorasick::search(const string& text){
    auto curr = root;
    vector<Match> result;

    for(int i = 0; i < text.size(); i++){
        char ch = text[i];
        while(curr != root && (curr->children.find(ch) == curr->children.end())){
            curr = curr->fail;
        }

        if (curr->children.find(ch) != curr->children.end()) {
            curr = curr->children[ch];
        } else {
            curr = root;
        }

        auto temp = curr;
        while(temp != nullptr){
            if(!temp->word.empty()){
                auto idx = i - temp->word.size() + 1;
                Match tempMatch;
                tempMatch.index = idx;
                tempMatch.word = temp->word;
                result.push_back(tempMatch);
            }
            temp = temp->dictlink;
        }
    }

    return result;
}
