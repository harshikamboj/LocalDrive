Getting Started
---------------
1. Build the Project

From the project root:
```bash
make
```
This compiles two executables:
- `api` the API server
- `test` the example client
2. Run the API Server
./api
The server will start on http://localhost:8080
3. Test the API
In a new terminal:
./test
This runs `test.cpp`, demonstrating how to:
- Sign up and log in
- Restore a password
- Upload, download, rename, delete, and list files

Using This API in Frontend
-------------
Required Folders:
If you want to use the API functions shown in `test.cpp`, copy these folders into your
project:
- `cpp-httplib/`
- `json/`

These provide the required libraries for HTTP and JSON handling.
Include in Your Code:

```cpp
#include "cpp-httplib/httplib.h"
#include "json/json.hpp"
```

Example Reference:
-----
Check out `test.cpp` to see exactly how to interact with the API from C++.


API Endpoints
-------------
| Method | Endpoint | Description |
|--------|---------------------------|-------------------------|
| GET | /api/signup | Register a new user |
| GET | /api/login | Log in with credentials |
| GET | /api/restore | Restore a user password |
| POST | /api/upload | Upload a file |
| GET | /api/download/:filename | Download a file |
| POST | /api/rename | Rename a file |
| POST | /api/delete | Delete a file |
| GET | /api/files | List all uploaded files |