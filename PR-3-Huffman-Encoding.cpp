#include <iostream>
#include <queue>
#include <map>
#include <string>
using namespace std;

struct Node {
    char ch;        // valid for leaves
    int freq;
    Node* left;
    Node* right;

    // Leaf constructor
    Node(char c, int f) : ch(c), freq(f), left(NULL), right(NULL) {}

    // Internal node constructor
    Node(Node* l, Node* r) : ch('\0'), freq(l->freq + r->freq), left(l), right(r) {}
};

// Min-heap comparator (smallest freq at top)
struct Cmp {
    bool operator()(const Node* a, const Node* b) const {
        return a->freq > b->freq;
    }
};

void buildCodes(Node* root, const string& prefix, map<char, string>& code) {
    if (!root) return;

    // If leaf: assign code (handle single-char case)
    if (root->left == NULL && root->right == NULL) {
        code[root->ch] = prefix.empty() ? "0" : prefix;
        return;
    }
    buildCodes(root->left,  prefix + "0", code);
    buildCodes(root->right, prefix + "1", code);
}

void freeTree(Node* root) {
    if (!root) return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

string encode(const string& s, const map<char, string>& code) {
    string out;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        map<char, string>::const_iterator it = code.find(c);
        if (it != code.end()) out += it->second;
    }
    return out;
}

string decode(const string& bits, Node* root) {
    string out;
    if (!root) return out;

    // Single-character special case: all bits correspond to that char
    if (root->left == NULL && root->right == NULL) {
        for (size_t i = 0; i < bits.size(); ++i) out.push_back(root->ch);
        return out;
    }

    Node* cur = root;
    for (size_t i = 0; i < bits.size(); ++i) {
        char b = bits[i];
        cur = (b == '0') ? cur->left : cur->right;
        if (cur && cur->left == NULL && cur->right == NULL) {
            out.push_back(cur->ch);
            cur = root;
        }
    }
    return out;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    cout << "Enter text to Huffman-encode:\n";
    string s;
    getline(cin, s);

    if (s.empty()) {
        cout << "Empty input.\n";
        return 0;
    }

    // 1) Frequency count
    map<char, int> freq;
    for (size_t i = 0; i < s.size(); ++i) ++freq[s[i]];

    // 2) Build min-heap of leaves
    priority_queue<Node*, vector<Node*>, Cmp> pq;
    for (map<char, int>::iterator it = freq.begin(); it != freq.end(); ++it) {
        pq.push(new Node(it->first, it->second));
    }

    // 3) Greedy merge
    if (pq.size() > 1) {
        while (pq.size() > 1) {
            Node* a = pq.top(); pq.pop();
            Node* b = pq.top(); pq.pop();
            pq.push(new Node(a, b));
        }
    }
    Node* root = pq.top();

    // 4) Generate codes
    map<char, string> code;
    buildCodes(root, "", code);

    // 5) Encode
    string bits = encode(s, code);

    // Output codes
    cout << "\nHuffman Codes (char : code)\n";
    for (map<char, string>::iterator it = code.begin(); it != code.end(); ++it) {
        char c = it->first;
        const string& cd = it->second;
        if (c == '\n')      cout << "\\n : " << cd << '\n';
        else if (c == '\t') cout << "\\t : " << cd << '\n';
        else if (c == ' ')  cout << "' ' : " << cd << '\n';
        else                cout << c << " : " << cd << '\n';
    }

    cout << "\nEncoded bitstring:\n" << bits << "\n";

    // 6) Decode to verify
    string decoded = decode(bits, root);
    cout << "\nDecoded text (verification):\n" << decoded << "\n";

    // Cleanup
    freeTree(root);
    return 0;
}

