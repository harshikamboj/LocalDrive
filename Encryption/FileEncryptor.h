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
* @brief Class responsible for file encrytpion and decryption. 
*/
class FileEncryptor {

    public:
        /*
        * @brief Creates an ecryptor object.
        * 
        * @param [in] password User-specific password.
        *
        * @par Returns
        *      Nothing.
        */
        FileEncryptor(const std::string& password);

        /*
        * @brief Checks whether the file selected for encryption is a text file. 
        * 
        * @param [in] file Name of the file the user has selected to encrypt.
        *
        * @return True if the file is a text file, false otherwise.
        */
        static bool isTextFile(const std::string& file);

        /*
        * @brief Encrypts the selected file. 
        * 
        * @param [in] inputFileName Name of the file the user wishes to encrypt. 
        *
        * @returns True if encryption is successful, false otherwise. 
        */
        bool encrypt(const std::string& inputFileName);

        /*
        * @brief Decrypts the selected file.
        * 
        * @param [in] inputFileName Name of the file the user wishes to decrypt. 
        *
        * @returns True if decryption is successful, false otherwise. 
        */
        bool decrypt(const std::string& inputFileName);

        /*
        * @brief Destroys an encryptor object. 
        *
        * @par Returns
        *      Nothing.
        */
        ~FileEncryptor();

    private:
        /*
        * @brief Creates a secure key from the user-specific passoword. 
        * 
        * @param [in] password User-specific password.
        *
        * @par Returns
        *      Nothing.
        */
        void generateKey(const std::string& password);

        /*
        * @brief AES encryption object using CryptoPP library.
        */
        CryptoPP::AES::Encryption aes;

        /*
        * @brief Constant size of AES block is 16 bytes
        */
        static const size_t AES_BLOCK_SIZE = 16;

        /*
        * @breif Container for the secure AES key. 
        */
        CryptoPP::byte key[AES_BLOCK_SIZE];   

        /*
        * @brief Container for the salt used in cryptographic operations.
        * Used to add randomness to key generation.
        */
        CryptoPP::byte salt[AES_BLOCK_SIZE];
};

#endif
