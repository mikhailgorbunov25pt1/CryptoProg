#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/osrng.h>
#include <cryptopp/pwdbased.h>
#include <cryptopp/sha.h>
#include <cryptopp/secblock.h>
#include <cryptopp/files.h>
#include <cryptopp/filters.h>
#include <filesystem>
#include <iostream>
#include <exception>
#include <stdexcept>
#include <string>

using namespace CryptoPP;

int main(int argc, char* argv[]) {
    if (argc != 4) {
        std::cerr << "Usage: cipher <encrypt|decrypt> <input> <output>\n";
        return 1;
    }

    try {
        const std::string mode = argv[1];
        if (mode != "encrypt" && mode != "decrypt")
            throw std::runtime_error("Invalid mode");

        if (std::filesystem::exists(argv[3]) &&
            std::filesystem::equivalent(argv[2], argv[3]))
            throw std::runtime_error("Input and output must be different files");

        std::string password;
        std::cerr << "Password: ";
        if (!std::getline(std::cin, password) || password.empty())
            throw std::runtime_error("Password is empty");

        std::string input, output;
        FileSource source(argv[2], true, new StringSink(input));

        SecByteBlock salt(16), iv(AES::BLOCKSIZE), key(32);
        const size_t header = salt.size() + iv.size();

        if (mode == "encrypt") {
            AutoSeededRandomPool rng;
            rng.GenerateBlock(salt, salt.size());
            rng.GenerateBlock(iv, iv.size());
        } else {
            if (input.size() < header + AES::BLOCKSIZE ||
                (input.size() - header) % AES::BLOCKSIZE != 0)
                throw std::runtime_error("Invalid encrypted file");
            salt.Assign(reinterpret_cast<const byte*>(input.data()), salt.size());
            iv.Assign(reinterpret_cast<const byte*>(input.data() + salt.size()), iv.size());
        }

        PKCS5_PBKDF2_HMAC<SHA256> pbkdf;
        pbkdf.DeriveKey(key, key.size(), 0,
            reinterpret_cast<const byte*>(password.data()), password.size(),
            salt, salt.size(), 600000);

        if (mode == "encrypt") {
            output.assign(reinterpret_cast<const char*>(salt.data()), salt.size());
            output.append(reinterpret_cast<const char*>(iv.data()), iv.size());
            CBC_Mode<AES>::Encryption enc;
            enc.SetKeyWithIV(key, key.size(), iv);
            StringSource data(input, true,
                new StreamTransformationFilter(enc, new StringSink(output),
                    StreamTransformationFilter::PKCS_PADDING));
        } else {
            CBC_Mode<AES>::Decryption dec;
            dec.SetKeyWithIV(key, key.size(), iv);
            StringSource data(input.substr(header), true,
                new StreamTransformationFilter(dec, new StringSink(output),
                    StreamTransformationFilter::PKCS_PADDING));
        }

        FileSink sink(argv[3]);
        sink.Put(reinterpret_cast<const byte*>(output.data()), output.size());
        sink.MessageEnd();
        std::cout << "OK\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << '\n';
        return 1;
    }
}
