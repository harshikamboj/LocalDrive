#include <iostream>
#include <fstream>
#include <filesystem>
#include <chrono>
#include <ctime>
#include <sstream>
#include "File.h"
#include "FileEncryptor.h"
#include <json/json.h> // Make sure jsoncpp is installed or linked in your project


// Download function to save data to a file
bool File::download(const std::string& data, const std::string& filename) {
    std::filesystem::create_directory("Files");  // Ensures directory exists

    // Check if the file is encrypted (i.e., has .enc extension)
    std::string fileToDownload = filename;
    if (fileToDownload.substr(fileToDownload.length() - 4) == ".enc") {
        FileEncryptor decryptor("password"); // Provide password for decryption
        std::string decryptedData;

        // Decrypt the file before downloading
        if (decryptor.decrypt(fileToDownload)) {
            // Read the decrypted data into memory
            std::ifstream decryptedFile("Files/" + filename, std::ios::binary);
            std::ostringstream ss;
            ss << decryptedFile.rdbuf();
            decryptedData = ss.str();
            decryptedFile.close();
            fileToDownload = fileToDownload.substr(0, fileToDownload.length() - 4); // Remove .enc extension for downloaded file
        }
        return File::download(decryptedData, fileToDownload);
    }

    // If not encrypted, proceed to save the file as usual
    std::ofstream outFile("Files/" + filename, std::ios::binary);
    if (outFile) {
        outFile.write(data.c_str(), data.size());
        outFile.close();
        return true;
    } else {
        return false;
    }
}

// Upload function to handle file encryption
std::string& File::upload(std::string& filename, std::string& fileData) {
    static std::string errorStr = "ERROR";  // Static string to handle error case
    
    std::ifstream inFile("Files/" + filename, std::ios::binary);
    if (inFile) {
        // Check if it's a text file and needs encryption
        FileEncryptor encryptor("password"); // Provide password for encryption
        if (encryptor.isTextFile(filename)) {
            if (!encryptor.encrypt("Files/" + filename)) {
                std::cerr << "Error encrypting file: " << filename << std::endl;
                return errorStr;  // Return error if encryption fails
            }
            filename += ".enc";  // Modify the filename to indicate encryption
        }

        // Read the file into the string
        std::ostringstream ss;
        ss << inFile.rdbuf();
        fileData = ss.str();
        inFile.close();

        // Log the file upload time to a JSON file
        logUploadTime(filename);

        return const_cast<std::string&>(filename);  // Return the filename on success
    } else {
        std::cerr << "Error: Could not open file " << filename << std::endl;
        return errorStr;  // Return a reference to a special error string
    }
}


// Function to log the upload time and filename to a JSON file
void File::logUploadTime(const std::string& filename) {
    Json::Value logData;
    std::ifstream logFile("Files/upload_log.json", std::ifstream::binary);

    // If log file exists, read it
    if (logFile) {
        logFile >> logData;
        logFile.close();
    }

    // Get the current time and format it
    auto now = std::chrono::system_clock::now();
    std::time_t currentTime = std::chrono::system_clock::to_time_t(now);
    std::tm tm = *std::localtime(&currentTime);

    std::ostringstream timeStream;
    timeStream << std::put_time(&tm, "%m-%d-%Y %H:%M");
    std::string uploadTime = timeStream.str();

    // Add the new entry to the JSON log
    Json::Value newEntry;
    newEntry["filename"] = filename;
    newEntry["time"] = uploadTime;
    logData.append(newEntry);

    // Write the updated log back to the file
    std::ofstream outFile("Files/upload_log.json", std::ofstream::binary);
    outFile << logData;
    outFile.close();
}

// Remove a file from the "Files" directory
bool File::removeFile(const std::string& filename) {
    try {
        std::filesystem::remove("Files/" + filename);
        return true;
    } catch (const std::exception& e) {
        // For any error removing the file
        return false;
    }
}

// Rename a file (only change the name, not the extension)
bool File::renameFile(const std::string& oldFilename, const std::string& newFilename) {
    // Check if the extensions match
    std::string oldExtension = oldFilename.substr(oldFilename.find_last_of("."));
    std::string newExtension = newFilename.substr(newFilename.find_last_of("."));

    if (oldExtension != newExtension) {
        std::cerr << "Error: The file extensions must match." << std::endl;
        return false;
    }

    try {
        std::filesystem::rename("Files/" + oldFilename, "Files/" + newFilename);
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error renaming file: " << e.what() << std::endl;
        return false;
    }
}

// List all file names in the "Files" directory
std::vector<std::string> File::listFiles() {
    std::vector<std::string> fileNames;

    try {
        for (const auto& entry : std::filesystem::directory_iterator("Files")) {
            if (entry.is_regular_file()) {
                fileNames.push_back(entry.path().filename().string());
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error listing files: " << e.what() << std::endl;
    }

    return fileNames;
}
