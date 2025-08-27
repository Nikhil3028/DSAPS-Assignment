#include <iostream>
#include <string>
using namespace std;

// trie node
struct Node {
    Node* links[26];
    bool flag = false;

    bool cont_lett(char ch) {
        return (links[ch - 'a'] != NULL);
    }

    void push(char ch, Node* node) {
        links[ch - 'a'] = node;
    }

    Node* pull(char ch) {
        return links[ch - 'a'];
    }

    void setEOW() {
        flag = true;
    }

    bool isEOW() {
        return flag;
    }
};

// trie structure
struct Trie {
    Node* root;

    Trie() {
        root = new Node();
    }

    // function for inserting a word
    void ins_word(string word) {
        Node* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->cont_lett(word[i])) {
                node->push(word[i], new Node());
            }
            node = node->pull(word[i]);
        }
        node->setEOW();
    }

    // function for searching a word
    bool s_word(string word) {
        Node* node = root;
        for (int i = 0; i < word.size(); i++) {
            if (!node->cont_lett(word[i])) {
                return false;
            }
            node = node->pull(word[i]);
        }
        return node->isEOW();
    }

    // collect words for autocomplete
    void f_word(Node* curr, string path, string sugg[], int &total) {
        if (curr->isEOW()) {
            sugg[total++] = path;
        }
        for (char ch = 'a'; ch <= 'z'; ch++) {
            if (curr->cont_lett(ch)) {
                f_word(curr->pull(ch), path + ch, sugg, total);
            }
        }
    }

    // function for autocomplete
    int auto_c(string start, string sugg[], int maxLimit) {
        Node* curr = root;
        int total = 0;

        for (char c : start) {
            if (!curr->cont_lett(c)) {
                return 0;
            }
            curr = curr->pull(c);
        }

        f_word(curr, start, sugg, total);

        return total;
    }

    // function for edit distance
    int editDistance(string a, string b) {
        int n = a.size(), m = b.size();
        int t[n+1][m+1];

        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                if (i == 0) t[i][j] = j;
                else if (j == 0) t[i][j] = i;
                else if (a[i-1] == b[j-1]) t[i][j] = t[i-1][j-1];
               else t[i][j] = 1 + min(t[i-1][j], min(t[i][j-1], t[i-1][j-1]));
            }
        }
        return t[n][m];
    }

    // collecting all the words for aut

    void collect_words(Node* node, string path, string words[], int &count) {
        if (node->isEOW()) {
            words[count++] = path;
        }
        for (char c = 'a'; c <= 'z'; c++) {
            if (node->cont_lett(c)) {
                collect_words(node->pull(c), path + c, words, count);
            }
        }
    }

    // function for autocoreect  if(edit distance <= 3)
    int a_corr(string word, string sugg[]) {
        string dict[1000];
        int count = 0;
        collect_words(root, "", dict, count);

        int total = 0;
        for (int i = 0; i < count; i++) {
            int d = editDistance(word, dict[i]);
            if (d <= 3) {
                sugg[total++] = dict[i];
            }
        }

        return total;
    }
};

// reading input words
void readWords(Trie &trie, int n) {
    for (int i = 0; i < n; i++) {
        string word;
        cin >> word;
        trie.ins_word(word);
    }
}

// main function
int main() {
    Trie trie;
    int n, q;
    cin >> n >> q;
    
    readWords(trie, n);

    for (int i = 0; i < q; i++) {
        int op;
        string word;
        cin >> op >> word;

        if (op == 1) {
            cout << (trie.s_word(word) ? 1 : 0) << endl;
        }
        else if (op == 2) {
            string results[1000];
            int cnt = trie.auto_c(word, results, 1000);
            cout << cnt << endl;
            for (int j = 0; j < cnt; j++) {
                cout << results[j] << endl;
            }
        }
        else if (op == 3) {
            string sugg[1000];
            int cnt = trie.a_corr(word, sugg);
            cout << cnt << endl;
            for (int j = 0; j < cnt; j++) {
                cout << sugg[j] << endl;
            }
        }
    }
    return 0;
}
