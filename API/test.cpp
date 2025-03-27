#include <iostream> 
#include <fstream>
#include <sstream>

#include "cpp-httplib/httplib.h"
#include  "json/json.hpp"

bool login(const std::string& username, const std::string& password);
bool signup(const std::string& username, const std::string& password);
std::string restore_password(const std::string& username);
bool upload_file(const std::string& filepath);
bool download_file(const std::string& filename);
bool rename_file(const std::string& old_name, const std::string& new_name);
bool delete_file(const std::string& filename);
std::vector<std::string> list_files();


int main() {

    // Users

    // sign-up
    if (signup("admin", "123456")) {
        std::cout << "Signup successful\n";
    } else {
        std::cout << "User already exists\n";
    }


    //login
    if (login("admin", "123456")) {
        std::cout << "Login successful\n";
    } else {
        std::cout << "Invalid credentials\n";
    }



    // restore password
    std::string password = restore_password("admin");
    if (!password.empty()) {
        std::cout << "Password for admin: " << password << "\n";
    } else {
        std::cout << "User not found\n";
    }

    
    // Files

    //upload a file to server
    
    if (upload_file("example.txt")) {
        std::cout << "Upload successful\n";
    } else {
        std::cout << "Upload failed\n";
    }
    

    //download a file from server
    if (download_file("example.txt")) {
        std::cout << "Download successful. File saved in current directory\n";
    } else {
        std::cout << "Download failed\n";
    }


    // list all files 
    auto files = list_files();
    std::cout << "List of all files:\n";
    for (const auto& f : files) {
        std::cout <<  f << '\n';
    }

    // rename a file
    if (rename_file("example.txt", "new.txt")) {
        std::cout << "Rename successful\n";
    } else {
        std::cout << "Rename failed\n";
    }
    

    // delete a file 
    if (delete_file("new.txt")) {
        std::cout << "File deleted\n";
    } else {
        std::cout << "Delete failed\n";
    }


    return 0;
}


bool login(const std::string& username, const std::string& password) {
    httplib::Client cli("http://localhost:8080");

    std::string query = "/api/login?username=" + username + "&password=" + password;
    auto res = cli.Get(query.c_str());

    return res && res->status == 200 && res->body == "true";
}

bool signup(const std::string& username, const std::string& password) {
    httplib::Client cli("http://localhost:8080");

    std::string query = "/api/signup?username=" + username + "&password=" + password;
    auto res = cli.Get(query.c_str());

    return res && res->status == 200 && res->body == "true";
}

std::string restore_password(const std::string& username) {
    httplib::Client cli("http://localhost:8080");

    std::string query = "/api/restore?username=" + username;
    auto res = cli.Get(query.c_str());

    if (res && res->status == 200) {
        return res->body;
    }
    return "";
}


bool upload_file(const std::string& filepath) {
    // Extract filename from path
    std::string filename = filepath.substr(filepath.find_last_of("/\\") + 1);

    // Read file content
    std::ifstream ifs(filepath, std::ios::binary);
    if (!ifs.is_open()) return false;

    std::stringstream buffer;
    buffer << ifs.rdbuf();

    // Setup client and form data
    httplib::Client cli("http://localhost:8080");
    httplib::MultipartFormDataItems items = {
        { "file", buffer.str(), filename, "application/octet-stream" }
    };

    auto res = cli.Post("/api/upload", items);
    return res && res->status == 200;
}



bool download_file(const std::string& filename) {
    httplib::Client cli("http://localhost:8080");

    auto res = cli.Get(("/api/download/" + filename).c_str());
    if (res && res->status == 200) {
        std::ofstream ofs(filename, std::ios::binary); 
        ofs << res->body;
        return true;
    }
    return false;
}




bool rename_file(const std::string& old_name, const std::string& new_name) {
    httplib::Client cli("http://localhost:8080");
    std::string body = "old=" + old_name + "&new=" + new_name;
    auto res = cli.Post("/api/rename", body, "application/x-www-form-urlencoded");
    return res && res->status == 200;
}

bool delete_file(const std::string& filename) {
    httplib::Client cli("http://localhost:8080");
    std::string body = "file=" + filename;
    auto res = cli.Post("/api/delete", body, "application/x-www-form-urlencoded");
    return res && res->status == 200;
}

std::vector<std::string> list_files() {
    httplib::Client cli("http://localhost:8080");
    auto res = cli.Get("/api/files");

    std::vector<std::string> result;
    if (res && res->status == 200) {
        auto json_data = nlohmann::json::parse(res->body);
        for (const auto& item : json_data) {
            result.push_back(item);
        }
    }
    return result;
}