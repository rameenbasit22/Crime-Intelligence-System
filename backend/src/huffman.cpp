#include "huffman.h"
using namespace std;

struct HuffNode
{
    int symbol;
    long long weight;
    int left;
    int right;
};

static int take_smallest(vector<int> &active, const vector<HuffNode> &nodes)
{
    size_t best = 0;
    for (size_t i = 1; i < active.size(); i++)
    {
        const HuffNode &candidate = nodes[active[i]];
        const HuffNode &current = nodes[active[best]];
        if (candidate.weight < current.weight || (candidate.weight == current.weight && active[i] < active[best]))
        {
            best = i;
        }
    }
    int chosen = active[best];
    active.erase(active.begin() + best);
    return chosen;
}

static int build_tree(const vector<SymbolCount> &table, vector<HuffNode> &nodes)
{
    nodes.clear();
    vector<int> active;
    for (size_t i = 0; i < table.size(); i++)
    {
        HuffNode leaf;
        leaf.symbol = table[i].symbol;
        leaf.weight = table[i].count;
        leaf.left = -1;
        leaf.right = -1;
        nodes.push_back(leaf);
        active.push_back((int)i);
    }

    if (active.empty())
    {
        return -1;
    }

    if (active.size() == 1)
    {
        HuffNode root;
        root.symbol = -1;
        root.weight = nodes[0].weight;
        root.left = 0;
        root.right = -1;
        nodes.push_back(root);
        return (int)nodes.size() - 1;
    }

    while (active.size() > 1)
    {
        int first = take_smallest(active, nodes);
        int second = take_smallest(active, nodes);

        HuffNode parent;
        parent.symbol = -1;
        parent.weight = nodes[first].weight + nodes[second].weight;
        parent.left = first;
        parent.right = second;
        nodes.push_back(parent);
        active.push_back((int)nodes.size() - 1);
    }
    return active[0];
}

static void make_codes(const vector<HuffNode> &nodes, int node, string &path, vector<string> &codes)
{
    if (nodes[node].symbol >= 0)
    {
        codes[nodes[node].symbol] = path;
        return;
    }
    if (nodes[node].left != -1)
    {
        path.push_back('0');
        make_codes(nodes, nodes[node].left, path, codes);
        path.pop_back();
    }
    if (nodes[node].right != -1)
    {
        path.push_back('1');
        make_codes(nodes, nodes[node].right, path, codes);
        path.pop_back();
    }
}

bool Huffman::encode(const string &text, vector<SymbolCount> &table, string &data)
{
    table.clear();
    data.clear();
    if (text.empty())
    {
        return true;
    }

    int counts[256];
    for (int i = 0; i < 256; i++)
    {
        counts[i] = 0;
    }
    for (size_t i = 0; i < text.size(); i++)
    {
        counts[(unsigned char)text[i]]++;
    }
    for (int symbol = 0; symbol < 256; symbol++)
    {
        if (counts[symbol] > 0)
        {
            SymbolCount entry;
            entry.symbol = symbol;
            entry.count = counts[symbol];
            table.push_back(entry);
        }
    }

    vector<HuffNode> nodes;
    int root = build_tree(table, nodes);
    vector<string> codes(256);
    string path;
    make_codes(nodes, root, path, codes);

    unsigned char current = 0;
    int bits_in_current = 0;
    for (size_t i = 0; i < text.size(); i++)
    {
        const string &code = codes[(unsigned char)text[i]];
        for (size_t b = 0; b < code.size(); b++)
        {
            current = current * 2;
            if (code[b] == '1')
            {
                current = current + 1;
            }
            bits_in_current++;
            if (bits_in_current == 8)
            {
                data.push_back((char)current);
                current = 0;
                bits_in_current = 0;
            }
        }
    }
    if (bits_in_current > 0)
    {
        while (bits_in_current < 8)
        {
            current = current * 2;
            bits_in_current++;
        }
        data.push_back((char)current);
    }
    return true;
}

bool Huffman::decode(const vector<SymbolCount> &table, const string &data, int original_size, string &text)
{
    text.clear();
    if (original_size < 0)
    {
        return false;
    }
    if (original_size == 0)
    {
        return table.empty() && data.empty();
    }
    if (table.empty())
    {
        return false;
    }

    long long total = 0;
    for (size_t i = 0; i < table.size(); i++)
    {
        if (table[i].symbol < 0 || table[i].symbol > 255 || table[i].count < 1)
        {
            return false;
        }
        total = total + table[i].count;
    }
    if (total != original_size)
    {
        return false;
    }

    vector<HuffNode> nodes;
    int root = build_tree(table, nodes);

    int node = root;
    size_t bit_index = 0;
    while ((int)text.size() < original_size)
    {
        if (bit_index >= data.size() * 8)
        {
            return false;
        }
        int bit = ((unsigned char)data[bit_index / 8] >> (7 - bit_index % 8)) & 1;
        bit_index++;

        if (bit == 0)
        {
            node = nodes[node].left;
        }
        else
        {
            node = nodes[node].right;
        }
        if (node == -1)
        {
            return false;
        }
        if (nodes[node].symbol >= 0)
        {
            text.push_back((char)nodes[node].symbol);
            node = root;
        }
    }
    return true;
}
