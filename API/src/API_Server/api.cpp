#include "../../cpp-httplib/httplib.h"
#include "routes.h"

/**
 * @file api.cpp
 * @brief Entry point for the API server.
 *
 * This file initializes an httplib::Server instance, registers the API routes,
 * and starts the server listening on localhost:8080.
 */

/**
 * @brief Main function that sets up the server and starts listening.
 *
 * @return int Exit status of the application.
 */
int main() {
    httplib::Server svr;

    // Register routes from routes.h
    setup_routes(svr);

    // Start the server listening on localhost at port 8080.
    svr.listen("localhost", 8080);
}
