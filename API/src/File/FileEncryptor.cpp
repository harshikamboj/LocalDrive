#include <stdio.h>
#include <stdlib.h>
#include "FileEncryptor.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <set>
#include <cstdio>

/**
 * @file FileEncryptor.cpp
 * @brief Implements the FileEncryptor class and helper functions for file encryption and decryption.
 */

/**
 * @brief Constructs a FileEncryptor object and generates a random salt.
 *
 * Uses the provided password to derive the AES key.
 *
 * @param password The password used for key generation.
 */
FileEncryptor::FileEncryptor(const std::string& password) {
    // Generate a random salt for PBKDF2 key derivation
    CryptoPP::AutoSeededRandomPool prng;
    prng.GenerateBlock(salt, AES_BLOCK_SIZE);

    generateKey(password);
}

/**
 * @brief Generates a 128-bit key from the password and salt using PBKDF2.
 *
 * @param password The password used to derive the key.
 */
void FileEncryptor::generateKey(const std::string& password) {
    // Derive a 128-bit key from the user passcode and salt using PBKDF2
    CryptoPP::PKCS5_PBKDF2_HMAC<CryptoPP::SHA1> pbkdf2;
    pbkdf2.DeriveKey(key, AES_BLOCK_SIZE, 0, reinterpret_cast<const CryptoPP::byte*>(password.c_str()), password.size(), salt, AES_BLOCK_SIZE, 10000, 0);

    // Initialize AES encryption/decryption key
    this->aes.SetKey(key, AES_BLOCK_SIZE);
}

/**
 * @brief Determines whether the input file is a text file.
 *
 * Checks the file extension against a set of known binary extensions and examines the file content.
 *
 * @param inputFile The file path to check.
 * @return true if the file is determined to be a text file, false otherwise.
 */
bool FileEncryptor::isTextFile(const std::string &inputFile)
{
    // Set of file extensions that are typically binary and should not be encrypted
    std::set<std::string> binaryExtensions = {".exe", ".bin", ".dll", ".so", ".jpg", ".jpeg", ".png", ".gif", ".mp4", ".mp3", ".zip", ".tar", ".rar"};

    // Check file extension
    size_t dotPos = inputFile.find_last_of(".");
    if (dotPos != std::string::npos) {
        std::string ext = inputFile.substr(dotPos);
        if (binaryExtensions.find(ext) != binaryExtensions.end()) {
            std::cerr << "File has a binary extension: " << inputFile << std::endl;
            return false;
        }
    }

    // Open the file in binary mode
    std::ifstream file(inputFile, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file: " << inputFile << std::endl;
        return false;
    }

    char ch;
    bool isText = true;
    size_t byteCount = 0;

    // Read the file byte by byte to check if it's a text file
    while (file.get(ch)) {
        byteCount++;

        // Check for null bytes or non-printable characters
        if (ch == '\0') {
            // Null byte is a clear indication that this is a binary file
            isText = false;
            break;
        }

        if (!(std::isprint(ch) || ch == '\n' || ch == '\r')) {
            isText = false;
            break;
        }

        if (byteCount > 10000) {
            break;
        }
    }

    file.close();

    return isText;
}

/**
 * @brief Encrypts the specified input file using AES encryption in CBC mode.
 *
 * The function writes the salt and IV to the output file before writing the encrypted content.
 *
 * @param inputFileName The name of the file to encrypt.
 * @return true if encryption is successful, false otherwise.
 */
bool FileEncryptor::encrypt(const std::string& inputFileName) {
     // Generate the output file name (inputFileName + .enc)
    std::string outputFileName = inputFileName + ".enc";
        
    if (!isTextFile(inputFileName)) {
        std::cerr << "Not a text file: " << inputFileName << std::endl;
        return false;
    }

    std::ifstream inputFile(inputFileName, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Failed to open input file for encryption." << std::endl;
        return false;
    }
    
    std::ofstream outputFile(outputFileName, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open output file for encryption." << std::endl;
        return false;
    }

    // Write the salt to the output file for use during decryption
    outputFile.write(reinterpret_cast<const char*>(salt), AES_BLOCK_SIZE);

    // Generate a random IV for each encryption (this ensures the same file encrypts differently each time)
    CryptoPP::byte iv[CryptoPP::AES::BLOCKSIZE];
    CryptoPP::AutoSeededRandomPool prng;
    prng.GenerateBlock(iv, AES_BLOCK_SIZE);

    // Write the IV to the output file
    outputFile.write(reinterpret_cast<const char*>(iv), AES_BLOCK_SIZE);

    // Set up CBC mode encryption
    CryptoPP::CBC_Mode<CryptoPP::AES>::Encryption encryption;
    encryption.SetKeyWithIV(key, AES_BLOCK_SIZE, iv, sizeof(iv));

    std::vector<CryptoPP::byte> buffer(16);  // AES block size is 16 bytes
    while (inputFile.read(reinterpret_cast<char*>(buffer.data()), buffer.size())) {
        encryption.ProcessData(buffer.data(), buffer.data(), buffer.size());
        outputFile.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
    }

    // Handle the last chunk if it's not a multiple of AES block size
    size_t bytesRead = inputFile.gcount();
    if (bytesRead > 0) {
        encryption.ProcessData(buffer.data(), buffer.data(), bytesRead);
        outputFile.write(reinterpret_cast<const char*>(buffer.data()), bytesRead);
    }

    std::cout << "File encrypted successfully! Output file: " << outputFileName << std::endl;
    return true;
}

/**
 * @brief Decrypts the specified encrypted file using AES decryption in CBC mode.
 *
 * Reads the salt and IV from the encrypted file and writes the decrypted content to an output file.
 *
 * @param inputFileName The name of the file to decrypt.
 * @return true if decryption is successful, false otherwise.
 */
bool FileEncryptor::decrypt(const std::string& inputFileName) {
    // Generate the output file name (remove .enc if it exists)
    std::string outputFileName = inputFileName;
    if (outputFileName.substr(outputFileName.length() - 4) == ".enc") {
        outputFileName = outputFileName.substr(0, outputFileName.length() - 4);  // Strip .enc extension
    }

    std::ifstream inputFile(inputFileName, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Failed to open input file for decryption." << std::endl;
        return false;
    }

    std::ofstream outputFile(outputFileName, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open output file for decryption." << std::endl;
        return false;
    }

    // Read the salt from the input file (the salt is used for key derivation)
    inputFile.read(reinterpret_cast<char*>(salt), AES_BLOCK_SIZE);
    if (inputFile.gcount() != AES_BLOCK_SIZE) {
        std::cerr << "Failed to read salt from encrypted file." << std::endl;
        return false;
    }

    // Read the IV from the input file (used for AES CBC mode)
    CryptoPP::byte iv[CryptoPP::AES::BLOCKSIZE];
    inputFile.read(reinterpret_cast<char*>(iv), AES_BLOCK_SIZE);
    if (inputFile.gcount() != AES_BLOCK_SIZE) {
        std::cerr << "Failed to read IV from encrypted file." << std::endl;
        return false;
    }

    // Set up CBC mode decryption
    CryptoPP::CBC_Mode<CryptoPP::AES>::Decryption decryption;
    decryption.SetKeyWithIV(key, AES_BLOCK_SIZE, iv, sizeof(iv));

    std::vector<CryptoPP::byte> buffer(16);  // AES block size is 16 bytes
    while (inputFile.read(reinterpret_cast<char*>(buffer.data()), buffer.size())) {
        decryption.ProcessData(buffer.data(), buffer.data(), buffer.size());
        outputFile.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
    }

    // Handle the last chunk if it's not a multiple of AES block size
    size_t bytesRead = inputFile.gcount();
    if (bytesRead > 0) {
        decryption.ProcessData(buffer.data(), buffer.data(), bytesRead);
        outputFile.write(reinterpret_cast<const char*>(buffer.data()), bytesRead);
    }

    std::cout << "File decrypted successfully! Output file: " << outputFileName << std::endl;
    return true;
}

/**
 * @brief Destructor for the FileEncryptor class.
 */
FileEncryptor::~FileEncryptor() {
    // no special function
}

/**
 * @brief Encrypts a file using a simple XOR algorithm.
 *
 * Reads the input file byte-by-byte, applies XOR with the given key,
 * writes the result to a new file with ".enc" extension, and deletes the original file.
 *
 * @param filename The name of the file to encrypt.
 * @param key The XOR key used for encryption.
 */
void encryptFile(const std::string& filename, char key) {
    std::ifstream in(filename, std::ios::binary);
    std::ofstream out(filename + ".enc", std::ios::binary);

    char ch;
    while (in.get(ch)) {
        out.put(ch ^ key);
    }

    in.close();
    out.close();
    std::remove(filename.c_str()); // delete original
}

/**
 * @brief Decrypts a file encrypted with a simple XOR algorithm.
 *
 * Reads the encrypted file byte-by-byte, applies XOR with the given key,
 * writes the decrypted content to a file (removing the ".enc" extension), and deletes the encrypted file.
 *
 * @param filename The name of the file to decrypt.
 * @param key The XOR key used for decryption.
 */
void decryptFile(const std::string& filename, char key) {
    std::ifstream in(filename, std::ios::binary);
    std::string outFile = filename.substr(0, filename.find_last_of('.'));
    std::ofstream out(outFile, std::ios::binary);

    char ch;
    while (in.get(ch)) {
        out.put(ch ^ key);
    }

    in.close();
    out.close();
    std::remove(filename.c_str()); // delete encrypted file
}
