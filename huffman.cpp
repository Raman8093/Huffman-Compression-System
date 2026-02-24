#include "huffman.h"

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <iterator>
#include <queue>
#include <utility>
#include <vector>

HuffmanCoding::Node::Node(char character, int frequency, int orderValue)
    : ch(character),
      freq(frequency),
      minChar(static_cast<unsigned char>(character)),
      order(orderValue),
      left(nullptr),
      right(nullptr) {}

HuffmanCoding::Node::Node(int frequency, Node* leftNode, Node* rightNode, int orderValue)
    : ch('\0'),
      freq(frequency),
      minChar(std::min(leftNode->minChar, rightNode->minChar)),
      order(orderValue),
      left(leftNode),
      right(rightNode) {}

bool HuffmanCoding::Compare::operator()(const Node* a, const Node* b) const {
    if (a->freq != b->freq) {
        return a->freq > b->freq;
    }

    if (a->minChar != b->minChar) {
        return a->minChar > b->minChar;
    }

    return a->order > b->order;
}

HuffmanCoding::HuffmanCoding() : root_(nullptr) {}

HuffmanCoding::~HuffmanCoding() {
    clearTree(root_);
    root_ = nullptr;
}

void HuffmanCoding::clearTree(Node* node) {
    if (node == nullptr) {
        return;
    }

    clearTree(node->left);
    clearTree(node->right);
    delete node;
}

void HuffmanCoding::buildFrequencyMap(const std::string& content) {
    frequencyMap_.clear();
    for (char ch : content) {
        ++frequencyMap_[ch];
    }
}

HuffmanCoding::Node* HuffmanCoding::buildTree(const std::unordered_map<char, int>& frequencyMap) {
    if (frequencyMap.empty()) {
        return nullptr;
    }

    std::priority_queue<Node*, std::vector<Node*>, Compare> minHeap;
    std::vector<std::pair<unsigned char, int>> entries;
    entries.reserve(frequencyMap.size());
    for (const auto& entry : frequencyMap) {
        entries.emplace_back(static_cast<unsigned char>(entry.first), entry.second);
    }

    std::sort(entries.begin(), entries.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });

    int orderCounter = 0;
    for (const auto& entry : entries) {
        minHeap.push(
            new Node(static_cast<char>(entry.first), entry.second, orderCounter++));
    }

    while (minHeap.size() > 1U) {
        Node* left = minHeap.top();
        minHeap.pop();
        Node* right = minHeap.top();
        minHeap.pop();

        Node* merged = new Node(left->freq + right->freq, left, right, orderCounter++);
        minHeap.push(merged);
    }

    return minHeap.top();
}

void HuffmanCoding::generateCodes(Node* node, const std::string& prefix) {
    if (node == nullptr) {
        return;
    }

    const bool isLeaf = (node->left == nullptr && node->right == nullptr);
    if (isLeaf) {
        codes_[node->ch] = prefix.empty() ? "0" : prefix;
        return;
    }

    generateCodes(node->left, prefix + "0");
    generateCodes(node->right, prefix + "1");
}

std::string HuffmanCoding::encode(const std::string& content) const {
    std::string encoded;
    encoded.reserve(content.size() * 2U);

    for (char ch : content) {
        auto it = codes_.find(ch);
        if (it != codes_.end()) {
            encoded += it->second;
        }
    }

    return encoded;
}

bool HuffmanCoding::decode(const std::string& encodedData, std::string& decodedText) const {
    decodedText.clear();

    if (root_ == nullptr) {
        return encodedData.empty();
    }

    const bool singleCharacterTree = (root_->left == nullptr && root_->right == nullptr);
    if (singleCharacterTree) {
        decodedText.assign(encodedData.size(), root_->ch);
        return true;
    }

    const Node* current = root_;
    for (char bit : encodedData) {
        if (bit == '0') {
            current = current->left;
        } else if (bit == '1') {
            current = current->right;
        } else {
            return false;
        }

        if (current == nullptr) {
            return false;
        }

        const bool isLeaf = (current->left == nullptr && current->right == nullptr);
        if (isLeaf) {
            decodedText.push_back(current->ch);
            current = root_;
        }
    }

    return current == root_;
}

bool HuffmanCoding::saveCompressedFile(
    const std::string& outputPath,
    const std::unordered_map<char, int>& frequencyMap,
    const std::string& encodedData) const {
    std::ofstream outFile(outputPath, std::ios::binary);
    if (!outFile) {
        std::cerr << "Error: Unable to create output file: " << outputPath << "\n";
        return false;
    }

    outFile << "HUF1\n";
    outFile << frequencyMap.size() << "\n";

    for (const auto& entry : frequencyMap) {
        const int asciiCode = static_cast<int>(static_cast<unsigned char>(entry.first));
        outFile << asciiCode << ' ' << entry.second << "\n";
    }

    outFile << encodedData.size() << "\n";
    outFile << encodedData;

    return true;
}

bool HuffmanCoding::loadCompressedFile(
    const std::string& compressedPath,
    std::unordered_map<char, int>& frequencyMap,
    std::string& encodedData) const {
    std::ifstream inFile(compressedPath, std::ios::binary);
    if (!inFile) {
        std::cerr << "Error: Unable to open compressed file: " << compressedPath << "\n";
        return false;
    }

    std::string magic;
    std::getline(inFile, magic);
    if (magic != "HUF1") {
        std::cerr << "Error: Invalid compressed file format.\n";
        return false;
    }

    std::size_t uniqueCount = 0;
    inFile >> uniqueCount;
    if (!inFile) {
        std::cerr << "Error: Corrupted header (unique character count).\n";
        return false;
    }

    frequencyMap.clear();
    for (std::size_t i = 0; i < uniqueCount; ++i) {
        int asciiCode = 0;
        int freq = 0;
        inFile >> asciiCode >> freq;

        if (!inFile || asciiCode < 0 || asciiCode > 255 || freq < 0) {
            std::cerr << "Error: Corrupted frequency map in compressed file.\n";
            return false;
        }

        frequencyMap[static_cast<char>(asciiCode)] = freq;
    }

    std::size_t expectedEncodedLength = 0;
    inFile >> expectedEncodedLength;
    if (!inFile) {
        std::cerr << "Error: Corrupted encoded data length.\n";
        return false;
    }

    inFile >> std::ws;
    std::string rawEncoded((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());

    encodedData.clear();
    encodedData.reserve(rawEncoded.size());
    for (char ch : rawEncoded) {
        if (ch == '0' || ch == '1') {
            encodedData.push_back(ch);
            continue;
        }

        if (std::isspace(static_cast<unsigned char>(ch)) != 0) {
            continue;
        }

        std::cerr << "Error: Encoded data contains invalid characters.\n";
        return false;
    }

    if (encodedData.size() != expectedEncodedLength) {
        std::cerr << "Error: Encoded data length mismatch.\n";
        return false;
    }

    return true;
}

std::size_t HuffmanCoding::getFileSizeBytes(const std::string& path) {
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file) {
        return 0;
    }

    return static_cast<std::size_t>(file.tellg());
}

void HuffmanCoding::displayCodeTable() const {
    std::vector<std::pair<unsigned char, std::string>> sortedCodes;
    sortedCodes.reserve(codes_.size());

    for (const auto& entry : codes_) {
        sortedCodes.emplace_back(static_cast<unsigned char>(entry.first), entry.second);
    }

    std::sort(sortedCodes.begin(), sortedCodes.end(),
              [](const auto& a, const auto& b) { return a.first < b.first; });

    std::cout << "\nHuffman Codes Table\n";
    std::cout << "-------------------\n";
    if (sortedCodes.empty()) {
        std::cout << "(empty)\n";
        return;
    }

    for (const auto& entry : sortedCodes) {
        const unsigned char ch = entry.first;
        std::cout << "ASCII " << std::setw(3) << static_cast<int>(ch) << "  ";

        if (std::isprint(ch) != 0) {
            std::cout << "'" << static_cast<char>(ch) << "'";
        } else {
            std::cout << "(non-printable)";
        }

        std::cout << "  ->  " << entry.second << '\n';
    }
}

bool HuffmanCoding::compressFile(const std::string& inputPath, const std::string& outputPath) {
    std::ifstream inFile(inputPath, std::ios::binary);
    if (!inFile) {
        std::cerr << "Error: Unable to open input file: " << inputPath << "\n";
        return false;
    }

    const std::string content((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());

    clearTree(root_);
    root_ = nullptr;
    frequencyMap_.clear();
    codes_.clear();

    buildFrequencyMap(content);
    root_ = buildTree(frequencyMap_);
    generateCodes(root_, "");

    const std::string encodedData = encode(content);
    if (!saveCompressedFile(outputPath, frequencyMap_, encodedData)) {
        return false;
    }

    const std::size_t originalSizeBytes = content.size();
    const std::size_t outputSizeBytes = getFileSizeBytes(outputPath);
    const std::size_t encodedBits = encodedData.size();

    std::cout << "\nCompression Summary\n";
    std::cout << "-------------------\n";
    std::cout << "Original size          : " << originalSizeBytes << " bytes\n";
    std::cout << "Encoded data size      : " << encodedBits << " bits\n";
    std::cout << "Saved file size        : " << outputSizeBytes << " bytes\n";

    if (originalSizeBytes == 0U) {
        std::cout << "Compression ratio      : N/A (empty input file)\n";
    } else {
        const double originalBits = static_cast<double>(originalSizeBytes) * 8.0;
        const double ratioPercent = (static_cast<double>(encodedBits) / originalBits) * 100.0;
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Compression ratio      : " << ratioPercent << "% (encoded bits / original bits)\n";
        std::cout.unsetf(std::ios::floatfield);
    }

    displayCodeTable();
    return true;
}

bool HuffmanCoding::decompressFile(const std::string& compressedPath, const std::string& outputPath) {
    std::unordered_map<char, int> loadedFrequencyMap;
    std::string encodedData;

    if (!loadCompressedFile(compressedPath, loadedFrequencyMap, encodedData)) {
        return false;
    }

    clearTree(root_);
    root_ = nullptr;
    frequencyMap_ = loadedFrequencyMap;
    codes_.clear();

    root_ = buildTree(frequencyMap_);
    generateCodes(root_, "");

    std::string decodedText;
    if (!decode(encodedData, decodedText)) {
        std::cerr << "Error: Failed to decode compressed data (corrupted stream).\n";
        return false;
    }

    std::ofstream outFile(outputPath, std::ios::binary);
    if (!outFile) {
        std::cerr << "Error: Unable to create output file: " << outputPath << "\n";
        return false;
    }

    outFile << decodedText;

    std::cout << "\nDecompression Summary\n";
    std::cout << "---------------------\n";
    std::cout << "Compressed stream bits: " << encodedData.size() << "\n";
    std::cout << "Recovered text size   : " << decodedText.size() << " bytes\n";
    std::cout << "Output path           : " << outputPath << "\n";

    return true;
}
