#ifndef FILE_H
#define FILE_H

#include <vector>
#include <string>

class File {
    public:
        // Download function to save data to a file
        bool download(const std::string& data, const std::string& filename);

        // Upload function to read a file and log the upload details to a JSON file
        std::string& upload(std::string& filename, std::string& fileData);

        // Method to remove a file from the "Files" directory
        bool removeFile(const std::string& filename);

        // Method to rename a file (only the name, not the extension)
        bool renameFile(const std::string& oldFilename, const std::string& newFilename);

        // Method to list all files in the "Files" directory
        std::vector<std::string> listFiles();

    private:
        // Function to log the upload time and filename to a JSON file
        void logUploadTime(const std::string& filename);
};


#endif