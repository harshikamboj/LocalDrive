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

/**
 * @file FileEncryptor.h
 * @brief Declaration of the FileEncryptor class and helper functions for file encryption and decryption.
 */

/**
 * @class FileEncryptor
 * @brief Provides methods for encrypting and decrypting files using AES encryption.
 */
class FileEncryptor {

    public:
        /**
         * @brief Constructor that initializes the encryption key using the provided password.
         * @param password The password used to derive the encryption key.
         */
        FileEncryptor(const std::string& password);

        /**
         * @brief Checks if a given file is a text file.
         * @param file The path to the file.
         * @return true if the file is determined to be text, false otherwise.
         */
        static bool isTextFile(const std::string& file);

        /**
         * @brief Encrypts the specified input file.
         * @param inputFileName The name of the file to encrypt.
         * @return true if encryption is successful, false otherwise.
         */
        bool encrypt(const std::string& inputFileName);

        /**
         * @brief Decrypts the specified input file.
         * @param inputFileName The name of the file to decrypt.
         * @return true if decryption is successful, false otherwise.
         */
        bool decrypt(const std::string& inputFileName);

        /**
         * @brief Destructor.
         */
        ~FileEncryptor();

    private:
        /**
         * @brief Generates the encryption key from the provided password using PBKDF2.
         * @param password The password used to derive the key.
         */
        void generateKey(const std::string& password);

        /// AES encryption instance.
        CryptoPP::AES::Encryption aes;
        /// Block size for AES.
        static const size_t AES_BLOCK_SIZE = 16;
        /// Derived key from the passcode.
        CryptoPP::byte key[AES_BLOCK_SIZE];
        /// Salt used for key derivation.
        CryptoPP::byte salt[AES_BLOCK_SIZE];
};

/**
 * @brief Encrypts a file using a simple XOR algorithm.
 *
 * This function reads the file, applies XOR with the given key to each byte,
 * writes the output to a new file with ".enc" extension, and deletes the original file.
 *
 * @param filename The name of the file to encrypt.
 * @param key The XOR key used for encryption.
 */
void encryptFile(const std::string& filename, char key);

/**
 * @brief Decrypts a file using a simple XOR algorithm.
 *
 * This function reads the encrypted file, applies XOR with the given key to each byte,
 * writes the output to a new file by removing the ".enc" extension, and deletes the encrypted file.
 *
 * @param filename The name of the file to decrypt.
 * @param key The XOR key used for decryption.
 */
void decryptFile(const std::string& filename, char key);

#endif
