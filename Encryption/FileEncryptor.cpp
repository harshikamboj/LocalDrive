#include <stdio.h>
#include <stdlib.h>
#include "FileEncryptor.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <set>

/*
* @details 
* Generates a random salt for key derivation.  
* Calls generateKey(password) to handle key derivation. 
*/
FileEncryptor::FileEncryptor(const std::string& password) {
    CryptoPP::AutoSeededRandomPool prng; 
    prng.GenerateBlock(salt, AES_BLOCK_SIZE); // Generate the 16 byte salt 

    generateKey(password); // Use helper function to create a secure key
}

/*
* @details 
* Uses PBKDF2 to create a secure encyrption key from the user's password and the salt generated in the constructor. 
*/
void FileEncryptor::generateKey(const std::string& password) {
    CryptoPP::PKCS5_PBKDF2_HMAC<CryptoPP::SHA1> pbkdf2;
    pbkdf2.DeriveKey(key, AES_BLOCK_SIZE, 0, reinterpret_cast<const CryptoPP::byte*>(password.c_str()), password.size(), salt, AES_BLOCK_SIZE, 10000, 0);

    // Initialize AES key
    this->aes.SetKey(key, AES_BLOCK_SIZE);
}

/*
* @details 
* Verifies the contents of the file and checks for invalid file extensions to determine whether the file can be ecnrypted. 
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

/*
* @details 
* Handles file errors before beginning encryption process. 
* Saves required fields for decryption in the ecrypted file before encrypting input file.
* Encrypts the file with the name provided as a parameter using CryptoPP's CBC Mode. 
*/
bool FileEncryptor::encrypt(const std::string& inputFileName) {
     // Generate the output file name (inputFileName + .enc)
    std::string outputFileName = inputFileName + ".enc";
        
    // Error: Desired file is not able to be encyrpted.
    if (!isTextFile(inputFileName)) {
        std::cerr << "Not a text file: " << inputFileName << std::endl;
        return false;
    }

    // Error: Desired file could not be opened. 
    std::ifstream inputFile(inputFileName, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Failed to open input file for encryption." << std::endl;
        return false;
    }
    
    // Error: File to store encrypted version of the input file could not be opened. 
    std::ofstream outputFile(outputFileName, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open output file for encryption." << std::endl;
        return false;
    }

    // Write the salt to the output file for use during decryption
    outputFile.write(reinterpret_cast<const char*>(salt), AES_BLOCK_SIZE);

    // Generate a random IV for each encryption 
    CryptoPP::byte iv[CryptoPP::AES::BLOCKSIZE];
    CryptoPP::AutoSeededRandomPool prng;
    prng.GenerateBlock(iv, AES_BLOCK_SIZE);

    // Write the IV to the output file
    outputFile.write(reinterpret_cast<const char*>(iv), AES_BLOCK_SIZE);

    // Set up CBC mode encryption
    CryptoPP::CBC_Mode<CryptoPP::AES>::Encryption encryption;
    encryption.SetKeyWithIV(key, AES_BLOCK_SIZE, iv, sizeof(iv));

    // Execute encryption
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

/*
* @details 
* Handles file errors before beginning encryption process.
* Reads and saves the salt and IV from the encrypted file for use in decryption.   
* Decrypts the file with the name provided as a parameter using CryptoPP's CBC Mode. 
*/
bool FileEncryptor::decrypt(const std::string& inputFileName) {
    // Generate the output file name (remove .enc if it exists)
    std::string outputFileName = inputFileName;

    // Error: Desired file is not able to be decyrpted.
    if (outputFileName.substr(outputFileName.length() - 4) == ".enc") {
        outputFileName = outputFileName.substr(0, outputFileName.length() - 4);  // Strip .enc extension
    }

    // Error: Desired file could not be opened. 
    std::ifstream inputFile(inputFileName, std::ios::binary);
    if (!inputFile.is_open()) {
        std::cerr << "Failed to open input file for decryption." << std::endl;
        return false;
    }

    // Error: File to store decrypted version of the input file could not be opened.
    std::ofstream outputFile(outputFileName, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open output file for decryption." << std::endl;
        return false;
    }

    // Read the salt from the input file 
    inputFile.read(reinterpret_cast<char*>(salt), AES_BLOCK_SIZE);
    if (inputFile.gcount() != AES_BLOCK_SIZE) {
        std::cerr << "Failed to read salt from encrypted file." << std::endl;
        return false;
    }

    // Read the IV from the input file 
    CryptoPP::byte iv[CryptoPP::AES::BLOCKSIZE];
    inputFile.read(reinterpret_cast<char*>(iv), AES_BLOCK_SIZE);
    if (inputFile.gcount() != AES_BLOCK_SIZE) {
        std::cerr << "Failed to read IV from encrypted file." << std::endl;
        return false;
    }

    // Set up CBC mode decryption
    CryptoPP::CBC_Mode<CryptoPP::AES>::Decryption decryption;
    decryption.SetKeyWithIV(key, AES_BLOCK_SIZE, iv, sizeof(iv));

    // Execute decryption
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

FileEncryptor::~FileEncryptor() {
    //no special function
}


