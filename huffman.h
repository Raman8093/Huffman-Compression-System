#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <string>
#include <unordered_map>

class HuffmanCoding {
public:
    HuffmanCoding();
    ~HuffmanCoding();

    bool compressFile(const std::string& inputPath, const std::string& outputPath);
    bool decompressFile(const std::string& compressedPath, const std::string& outputPath);
    void displayCodeTable() const;

private:
    struct Node {
        char ch;
        int freq;
        unsigned char minChar;
        int order;
        Node* left;
        Node* right;

        Node(char character, int frequency, int orderValue);
        Node(int frequency, Node* leftNode, Node* rightNode, int orderValue);
    };

    struct Compare {
        bool operator()(const Node* a, const Node* b) const;
    };

    Node* root_;
    std::unordered_map<char, int> frequencyMap_;
    std::unordered_map<char, std::string> codes_;

    void clearTree(Node* node);
    void buildFrequencyMap(const std::string& content);
    Node* buildTree(const std::unordered_map<char, int>& frequencyMap);
    void generateCodes(Node* node, const std::string& prefix);

    std::string encode(const std::string& content) const;
    bool decode(const std::string& encodedData, std::string& decodedText) const;

    bool saveCompressedFile(
        const std::string& outputPath,
        const std::unordered_map<char, int>& frequencyMap,
        const std::string& encodedData) const;

    bool loadCompressedFile(
        const std::string& compressedPath,
        std::unordered_map<char, int>& frequencyMap,
        std::string& encodedData) const;

    static std::size_t getFileSizeBytes(const std::string& path);
};

#endif
