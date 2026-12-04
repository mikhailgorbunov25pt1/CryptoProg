#include <cryptopp/sha.h>
#include <cryptopp/files.h>
#include <cryptopp/filters.h>
#include <cryptopp/hex.h>
#include <iostream>
#include <string>
#include <exception>

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: hash <file>\n";
        return 1;
    }

    try {
        CryptoPP::SHA256 sha;
        std::string digest;
        CryptoPP::FileSource source(argv[1], true,
            new CryptoPP::HashFilter(sha,
                new CryptoPP::HexEncoder(new CryptoPP::StringSink(digest), false)));
        std::cout << digest << '\n';
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
