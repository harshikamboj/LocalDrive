#ifndef USER_DB
#define USER_DB

#include <fstream>
#include <string>
#include <vector>
#include <filesystem>
namespace fs = std::filesystem;
#include  "../../json/json.hpp"

/**
 * @file user_db.h
 * @brief Provides functions to manage a JSON-based user database.
 */

/** @brief Path to the JSON file that stores user data. */
inline const std::string DB_FILE = "data/users.json";

/** @brief Alias for nlohmann::json. */
using json = nlohmann::json;

/**
 * @brief Loads the user database from a JSON file.
 *
 * If the file cannot be opened, returns an empty JSON array.
 *
 * @return json The loaded user data.
 */
inline json load_db() {
    std::ifstream file(DB_FILE);
    if (!file.is_open()) return json::array();
    json data;
    file >> data;
    return data;
}

/**
 * @brief Saves the provided user data to the JSON file.
 *
 * Creates the "data" directory if it does not exist.
 *
 * @param data The JSON object containing user data.
 */
inline void save_db(const json& data) {
    fs::create_directories("data");
    std::ofstream file(DB_FILE);
    file << data.dump(4);
}

/**
 * @brief Registers a new user.
 *
 * Checks if the username already exists; if not, adds the new user to the database.
 *
 * @param username The username of the new user.
 * @param password The password for the new user.
 * @return true If the user was added successfully.
 * @return false If the username already exists.
 */
inline bool newuser(const std::string& username, const std::string& password) {
    json data = load_db();
    for (const auto& user : data) {
        if (user["username"] == username) return false;
    }
    data.push_back({{"username", username}, {"password", password}});
    save_db(data);
    return true;
}

/**
 * @brief Retrieves the password for a given user.
 *
 * Searches the user database for the provided username and returns the corresponding password.
 *
 * @param username The username to search for.
 * @return std::string The user's password if found; otherwise, an empty string.
 */
inline std::string getuser(const std::string& username) {
    json data = load_db();
    for (const auto& user : data) {
        if (user["username"] == username)
            return user["password"];
    }
    return "";
}

#endif
