#include <iostream>
#include <memory>
#include <vector>
#include <queue>
#include <cassert>
#include "tree-node.hpp"
#include "tree.hpp"
#include "constants.hpp"

namespace Huffman_Tree{
    Freq_Map get_frequency(const std::string& text){
        Freq_Map result(Constants::MAX_CHAR, 0);
        for(auto ch: text){
            ++result[static_cast<int>(ch)];
        }
        return result;
    }
    
    struct Compare
    {
        bool operator()(const std::shared_ptr<Tree_Node>& first, const std::shared_ptr<Tree_Node>& second) const {
            return first->freq > second->freq;
        }
    };
    

    std::shared_ptr<Tree_Node> Tree::construct_tree(const std::string& text){
        if(text.empty()){
            return nullptr;
        }

        Freq_Map freq_map = get_frequency(text);

        std::priority_queue<
            std::shared_ptr<Tree_Node>,
            std::vector<std::shared_ptr<Tree_Node>>,
            Compare
        > pq;

        for(int i=0; i<Constants::MAX_CHAR; ++i){
            if(freq_map[i]){
                std::shared_ptr<Tree_Node> new_node = std::make_shared<Tree_Node>(static_cast<unsigned char>(i), freq_map[i]);
                pq.push(new_node);
            }
        }

        while (pq.size() > 1)
        {
            auto min_freq1 = pq.top();
            pq.pop();
            
            auto min_freq2 = pq.top();
            pq.pop();

            auto new_node = std::make_shared<Tree_Node>(Constants::SENTINAL_CHAR, min_freq1->freq + min_freq2->freq, min_freq1, min_freq2);
            pq.push(new_node);
        }

        assert(!pq.empty());
        return pq.top();
    }

    void Tree::generate_codes_util(std::shared_ptr<Tree_Node> root, std::string &curr) {
        if(!root) return;
        if(!root->left && !root->right){
            binary_codes[static_cast<int>(root->ch)] = curr;
            return;
        }
        assert(root->left && root->right);
        curr.push_back('0');
        generate_codes_util(root->left, curr);
        curr.pop_back();
        curr.push_back('1');
        generate_codes_util(root->right, curr);
        curr.pop_back();
    }

    Tree::Tree(const std::string& text)
    : m_root{ construct_tree(text) }
    , binary_codes{ std::vector<std::string>(Constants::MAX_CHAR) }
    {}

    void Tree::generate_codes() {
        // Handle the special case when only one character is present
        if(!m_root->left && !m_root->right){
            binary_codes[static_cast<int>(m_root->ch)] = Constants::ZERO;
            return;
        }
        std::string curr = "";
        generate_codes_util(m_root, curr);
    }

    void Tree::show_codes()
    {
        for(int i=0; i<Constants::MAX_CHAR; ++i){
            if(binary_codes[i].size()){
                std::cout << char(i) << " -> " << binary_codes[i] << '\n';
            }
        }
    }

    std::string Tree::get_code(unsigned char ch) const {
        return binary_codes[static_cast<int>(ch)];
    }

    const std::shared_ptr<Tree_Node> Tree::get_root() const {
        return m_root;
    }
}
