#include "huffman.h"

#include <iostream>
#include <limits>
#include <string>

namespace {

void printMenu() {
    std::cout << "\n============================================\n";
    std::cout << " Huffman-Based File Compression System\n";
    std::cout << "============================================\n";
    std::cout << "1. Compress File\n";
    std::cout << "2. Decompress File\n";
    std::cout << "3. Exit\n";
    std::cout << "Enter choice: ";
}

void clearInputState() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

}  // namespace

int main() {
    HuffmanCoding huffman;

    while (true) {
        printMenu();

        int choice = 0;
        if (!(std::cin >> choice)) {
            std::cout << "\nInvalid input. Please enter a number from 1 to 3.\n";
            clearInputState();
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            std::string inputPath;
            std::string outputPath;

            std::cout << "\nEnter input text file path: ";
            std::getline(std::cin, inputPath);
            std::cout << "Enter output compressed file path: ";
            std::getline(std::cin, outputPath);

            const bool ok = huffman.compressFile(inputPath, outputPath);
            if (ok) {
                std::cout << "\nCompression completed successfully.\n";
            } else {
                std::cout << "\nCompression failed.\n";
            }
        } else if (choice == 2) {
            std::string compressedPath;
            std::string outputPath;

            std::cout << "\nEnter compressed file path: ";
            std::getline(std::cin, compressedPath);
            std::cout << "Enter output decompressed file path: ";
            std::getline(std::cin, outputPath);

            const bool ok = huffman.decompressFile(compressedPath, outputPath);
            if (ok) {
                std::cout << "\nDecompression completed successfully.\n";
            } else {
                std::cout << "\nDecompression failed.\n";
            }
        } else if (choice == 3) {
            std::cout << "\nExiting program.\n";
            break;
        } else {
            std::cout << "\nInvalid choice. Please select 1, 2, or 3.\n";
        }
    }

    return 0;
}
