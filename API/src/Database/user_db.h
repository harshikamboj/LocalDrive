#ifndef USER_DB
#define USER_DB

#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
namespace fs = std::filesystem;
#include  "../../json/json.hpp"

inline const std::string DB_FILE = "data/users.json";
using json = nlohmann::json;

inline json load_db() {
    std::ifstream file(DB_FILE);
    if (!file.is_open()) return json::array();
    json data;
    file >> data;
    return data;
}

inline void save_db(const json& data) {
    fs::create_directories("data");
    std::ofstream file(DB_FILE);
    file << data.dump(4);
}

inline bool newuser(const std::string& username, const std::string& password) {
    json data = load_db();
    for (const auto& user : data) {
        if (user["username"] == username) return false;
    }
    data.push_back({{"username", username}, {"password", password}});
    save_db(data);
    return true;
}

inline std::string getuser(const std::string& username) {
    json data = load_db();
    for (const auto& user : data) {
        if (user["username"] == username)
            return user["password"];
    }
    return "";
}

#endif 
