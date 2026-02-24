#include <iostream>
#include <fstream>
using namespace std;

int main() {
    ofstream file("large_input.txt");

    for (int i = 0; i < 50000; i++) {
        file << "This is a sample compression test file. ";
        file << "Huffman coding works better with repeated patterns. ";
        file << "AAAAABBBBBCCCCCDDDDDEEEEE ";
    }

    file.close();
    cout << "Large test file generated successfully.\n";
    return 0;
}