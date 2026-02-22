#include <iostream>
#include <vector>
#include <cmath>
#include <string>
#include <iomanip>

bool isPowerOfTwo(unsigned int n) {
    return n > 0 && (n & (n - 1)) == 0;
}

int main() {
    unsigned int cacheSizeBytes, blockSizeBytes;
    std::cout << "Direct-Mapped Cache Simulator\n\n";
    std::cout << "Enter cache size in bytes (power of 2, e.g. 1024): ";
    std::cin >> cacheSizeBytes;
    std::cout << "Enter block size in bytes (power of 2, e.g. 32): ";
    std::cin >> blockSizeBytes;

    if (!isPowerOfTwo(cacheSizeBytes) || !isPowerOfTwo(blockSizeBytes) ||
        blockSizeBytes > cacheSizeBytes || cacheSizeBytes == 0 || blockSizeBytes == 0) {
        std::cout << "Error: Sizes must be powers of 2 and block size <= cache size.\n";
        return 1;
    }

    unsigned int numBlocks = cacheSizeBytes / blockSizeBytes;
    unsigned int blockOffsetBits = static_cast<unsigned int>(std::log2(blockSizeBytes));
    unsigned int indexBits = static_cast<unsigned int>(std::log2(numBlocks));

    std::vector<long long> cacheTags(numBlocks, -1LL);

    unsigned int hits = 0, misses = 0;

    std::cout << "\nCache config:\n";
    std::cout << "  Blocks: " << numBlocks << " (index bits: " << indexBits << ")\n";
    std::cout << "  Offset bits: " << blockOffsetBits << "\n\n";

    std::cout << "Enter hex addresses (e.g. 0x1000) or 'done' to finish:\n";

    std::string input;
    while (true) {
        std::cout << "> ";
        std::cin >> input;
        if (input == "done") break;

        unsigned long long address;
        try {
            if (input.substr(0, 2) == "0x" || input.substr(0, 2) == "0X") {
                address = std::stoull(input.substr(2), nullptr, 16);
            } else {
                address = std::stoull(input, nullptr, 10);
            }
        } catch (...) {
            std::cout << "Invalid address format.\n";
            continue;
        }

        unsigned long long offset = address & ((1ULL << blockOffsetBits) - 1);
        unsigned long long index  = (address >> blockOffsetBits) & ((1ULL << indexBits) - 1);
        unsigned long long tag    = address >> (blockOffsetBits + indexBits);

        std::cout << std::hex << std::setw(8) << std::setfill('0') << address << ": ";

        if (cacheTags[index] == static_cast<long long>(tag)) {
            hits++;
            std::cout << "Hit  (tag=" << std::hex << tag << ", index=" << index << ")\n";
        } else {
            misses++;
            cacheTags[index] = static_cast<long long>(tag);
            std::cout << "Miss (tag=" << std::hex << tag << ", index=" << index << ") → loaded\n";
        }
    }

    std::cout << "\nSimulation finished.\n";
    std::cout << "Hits:   " << hits << "\n";
    std::cout << "Misses: " << misses << "\n";
    double hitRate = (hits + misses > 0) ? (100.0 * hits / (hits + misses)) : 0.0;
    std::cout << "Hit rate: " << std::fixed << std::setprecision(1) << hitRate << "%\n";

    return 0;
}