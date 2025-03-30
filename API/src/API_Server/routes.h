#ifndef ROUTES_H
#define ROUTES_H

#include "../../cpp-httplib/httplib.h"
#include "../Database/user_db.h"
#include <filesystem>
#include  "../../json/json.hpp"
#include "../File/FileEncryptor.h"

namespace fs = std::filesystem;
std::string encryption_password = "encpsswd1234";
FileEncryptor encryptor(encryption_password);


inline void setup_routes(httplib::Server & svr) {
  // Log-in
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

  // sign-up
  svr.Get("/api/signup", [](const httplib::Request & req, httplib::Response & res) {
    auto username = req.get_param_value("username");
    auto password = req.get_param_value("password");

    if (newuser(username, password)) {
      res.set_content("true", "plain/text");
    } else {
      res.set_content("false", "plain/text");
    }
  });

  // restore password
  svr.Get("/api/restore", [](const httplib::Request & req, httplib::Response & res) {
    auto username = req.get_param_value("username");

    std::string password = getuser(username);

    if (!password.empty()) {
      res.set_content(password, "plain/text");
    } else {
      res.set_content("", "plain/text");
    }
  });


  // upload the files to the server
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


// download the files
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


// List all files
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



// Rename a file
svr.Post("/api/rename", [](const httplib::Request& req, httplib::Response& res) {
    auto old_name = req.get_param_value("old");
    auto new_name = req.get_param_value("new");

    std::string old_path = "Files/" + old_name + ".enc";
    std::string new_path = "Files/" + new_name + ".enc";

    if (fs::exists(old_path)) {
        fs::rename(old_path, new_path);
        std::cerr << "Rename." << std::endl;
        res.set_content("true", "plain/text");
    } else {
        res.set_content("false", "plain/text");
    }
});

// Delete a file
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