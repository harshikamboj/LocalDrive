#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <ostream>
#include "FileEncryptor.h"

int main () {
    std::string userPasscode = "myPassword";  // User-specific passcode
    FileEncryptor encryptor(userPasscode);  // Create encryptor

    // Test encryption
    std::string inputFile = "test.txt";  // Input text file
    if (encryptor.encrypt(inputFile)) {
        std::cout << "File encrypted successfully!" << std::endl;
    } else {
        std::cerr << "Encryption failed." << std::endl;
    }

    // Test decryption
    std::string encryptedFile = "test.txt.enc";  // Encrypted file
    if (encryptor.decrypt(encryptedFile)) {
        std::cout << "File decrypted successfully!" << std::endl;
    } else {
        std::cerr << "Decryption failed." << std::endl;
    }

    return 0;
}
