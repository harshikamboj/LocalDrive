#ifndef FILEENCRYPTOR_H
#define FILEENCRYPTOR_H

#include <string>
#include <vector>
#include "cryptopp/cryptlib.h"
#include "cryptopp/aes.h"
#include "cryptopp/modes.h"
#include "cryptopp/filters.h"
#include "cryptopp/osrng.h"
#include "cryptopp/hex.h"
#include "cryptopp/pwdbased.h"

class FileEncryptor {

    public:
        FileEncryptor(const std::string& password);
        static bool isTextFile(const std::string& file);
        bool encrypt(const std::string& inputFileName);
        bool decrypt(const std::string& inputFileName);
        ~FileEncryptor();

    private:
        void generateKey(const std::string& password);
        CryptoPP::AES::Encryption aes;
        static const size_t AES_BLOCK_SIZE = 16;
        CryptoPP::byte key[AES_BLOCK_SIZE];   // Derived key from passcode
        CryptoPP::byte salt[AES_BLOCK_SIZE];
};

void encryptFile(const std::string& filename, char key);
void decryptFile(const std::string& filename, char key);
#endif
