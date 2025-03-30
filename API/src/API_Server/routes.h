#ifndef ROUTES_H
#define ROUTES_H

#include "../../cpp-httplib/httplib.h"
#include "../Database/user_db.h"
#include <filesystem>
#include  "../../json/json.hpp"
#include "../File/FileEncryptor.h"

namespace fs = std::filesystem;

/** @brief Global encryption password used for file encryption. */
std::string encryption_password = "encpsswd1234";

/** @brief FileEncryptor instance initialized with the global encryption password. */
FileEncryptor encryptor(encryption_password);

/**
 * @brief Sets up the API routes for the HTTP server.
 *
 * This function registers various endpoints on the provided httplib::Server instance.
 * The endpoints include:
 * - /api/login: Verifies user credentials.
 * - /api/signup: Registers a new user.
 * - /api/restore: Restores/retrieves the user's password.
 * - /api/upload: Accepts file uploads and processes file encryption.
 * - /api/download/(.+): Provides file download functionality after decryption.
 * - /api/files: Lists all available files on the server.
 * - /api/rename: Renames an existing file.
 * - /api/delete: Deletes a specified file.
 *
 * @param svr Reference to the httplib::Server instance.
 */
inline void setup_routes(httplib::Server & svr) {

  /// @brief Login endpoint: Verifies user credentials provided via GET parameters "username" and "password".
  svr.Get("/api/login", [](const httplib::Request & req, httplib::Response & res) {
    auto username = req.get_param_value("username");
    auto password = req.get_param_value("password");

    std::string pswd = getuser(username);

    if (!pswd.empty() && pswd == password) {
      res.set_content("true", "plain/text");
    } else {
      res.set_content("false", "plain/text");
    }
  });

  /// @brief Sign-up endpoint: Registers a new user using GET parameters "username" and "password".
  svr.Get("/api/signup", [](const httplib::Request & req, httplib::Response & res) {
    auto username = req.get_param_value("username");
    auto password = req.get_param_value("password");

    if (newuser(username, password)) {
      res.set_content("true", "plain/text");
    } else {
      res.set_content("false", "plain/text");
    }
  });

  /// @brief Restore password endpoint: Retrieves and returns the password for a given username.
  svr.Get("/api/restore", [](const httplib::Request & req, httplib::Response & res) {
    auto username = req.get_param_value("username");

    std::string password = getuser(username);

    if (!password.empty()) {
      res.set_content(password, "plain/text");
    } else {
      res.set_content("", "plain/text");
    }
  });

  /// @brief Upload endpoint: Accepts file upload via multipart form data and saves the file, then encrypts it.
  svr.Post("/api/upload", [](const httplib::Request& req, httplib::Response& res) {
    if (req.is_multipart_form_data() && req.files.size() == 1) {
        const auto& file = req.files.begin()->second;

        std::string path = "Files/" + file.filename;
        std::ofstream ofs(path, std::ios::binary);
        ofs << file.content;
        ofs.close();

        /*if(!encryptor.encrypt("Files/" + file.filename)) {
          std::cerr << "Encryption failed." << std::endl;
          res.set_content("false", "plain/text");
          return;
        }*/

        encryptFile(path, 'K');

        res.set_content("true", "plain/text");
    } else {
        res.set_content("false", "plain/text");
    }
  });

  /// @brief Download endpoint: Decrypts and sends a requested file to the client.
  svr.Get(R"(/api/download/(.+))", [](const httplib::Request& req, httplib::Response& res) {
    std::string filename = req.matches[1];
    std::string filepath = "Files/" + filename;

    /*
    if (!encryptor.decrypt("Files/" + filename + ".enc")) {
      std::cerr << "Decryption failed." << std::endl;
      res.status = 404;
      res.set_content("File not found", "text/plain");
      return;
    }*/

    decryptFile(filepath + ".enc", 'K');

    std::ifstream ifs(filepath, std::ios::binary);

    if (!ifs.is_open()) {
        res.status = 404;
        res.set_content("File not found", "text/plain");
        return;
    }

    std::stringstream buffer;
    buffer << ifs.rdbuf();
    res.set_content(buffer.str(), "application/octet-stream");
    res.set_header("Content-Disposition", "attachment; filename=\"" + filename + "\"");

    encryptFile(filepath, 'K');
  });

  /// @brief List files endpoint: Returns a JSON array of file names (without the ".enc" extension) available in the "Files" directory.
  svr.Get("/api/files", [](const httplib::Request&, httplib::Response& res) {
    json files = json::array();
    for (const auto& entry : fs::directory_iterator("Files")) {
        if (entry.is_regular_file()) {
            std::string filename = entry.path().filename().string();
            if (filename.size() > 4 && filename.substr(filename.size() - 4) == ".enc") {
                filename = filename.substr(0, filename.size() - 4); // Remove ".enc"
                files.push_back(filename);
            }
        }
    }
    res.set_content(files.dump(), "application/json");
  });

  /// @brief Rename endpoint: Renames an existing file using GET parameters "old" for the current name and "new" for the new name.
  svr.Post("/api/rename", [](const httplib::Request& req, httplib::Response& res) {
    auto old_name = req.get_param_value("old");
    auto new_name = req.get_param_value("new");

    std::string old_path = "Files/" + old_name + ".enc";
    std::string new_path = "Files/" + new_name + ".enc";

    if (fs::exists(old_path)) {
        fs::rename(old_path, new_path);
        res.set_content("true", "plain/text");
    } else {
        res.set_content("false", "plain/text");
    }
  });

  /// @brief Delete endpoint: Deletes a specified file from the server using the GET parameter "file".
  svr.Post("/api/delete", [](const httplib::Request& req, httplib::Response& res) {
    auto name = req.get_param_value("file");
    std::string path = "Files/" + name + ".enc";

    if (fs::exists(path)) {
        fs::remove(path);
        res.set_content("true", "plain/text");
    } else {
        res.set_content("false", "plain/text");
    }
  });
}

#endif // ROUTES_H
