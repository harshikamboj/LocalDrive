#include "../../cpp-httplib/httplib.h"
#include "routes.h"

int main() {
    httplib::Server svr;

    // Register routes from routes.cpp
    setup_routes(svr);

    // Start the server
    svr.listen("localhost", 8080);
}
